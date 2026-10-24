#include "world/World.h"

#include "entities/Bullet.h"
#include "entities/Enemy.h"
#include "render/MeshFactory.h"
#include "world/CollisionManager.h"

#include <glad/glad.h>

#include <algorithm>
#include <array>

namespace {

// --- parametry rozgrywki (tu najłatwiej dostroić trudność) ---
constexpr int kStartLives = 3;
constexpr int kScorePerKill = 100;
constexpr int kScorePerSector = 500;
constexpr float kSectorCompleteSeconds = 3.0f;   // jak długo trwa przerwa po ukończeniu sektora

constexpr float kBaseEnemySpeed = 14.0f;         // prędkość wrogów w sektorze 1
constexpr float kSpeedPerSector = 3.0f;          // o tyle szybsi są wrogowie w każdym kolejnym sektorze
constexpr float kBaseSpawnInterval = 1.1f;       // odstęp między wrogami w sektorze 1 (s)
constexpr float kSpawnIntervalStep = 0.1f;       // o tyle krótszy w każdym kolejnym sektorze
constexpr float kMinSpawnInterval = 0.45f;

constexpr float kSpawnZ = -90.0f;                // wrogowie pojawiają się daleko, w mgle
constexpr float kEnemyY = 0.7f;
constexpr int kLaneCount = 5;                    // wrogowie lecą wzdłuż 5 torów siatki

constexpr float kFogNear = 35.0f;
constexpr float kFogFar = 95.0f;

// Kolor siatki zmienia się z każdym sektorem (po ostatnim zaczynamy od początku).
const std::array<glm::vec3, 6> kGridColors = {{
    {0.25f, 1.00f, 0.30f},   // zielony
    {0.10f, 0.90f, 1.00f},   // cyjan
    {1.00f, 0.90f, 0.20f},   // żółty
    {1.00f, 0.50f, 0.10f},   // pomarańczowy
    {0.60f, 0.35f, 1.00f},   // fiolet
    {1.00f, 0.25f, 0.25f},   // czerwony
}};

}  // namespace

World::World(const std::string& assetsDir)
    : phong_(assetsDir + "/shaders/phong.vert", assetsDir + "/shaders/phong.frag"),
      flat_(assetsDir + "/shaders/flat.vert", assetsDir + "/shaders/flat.frag"),
      shipMesh_(meshes::createShip()),
      enemyMesh_(meshes::createEnemy()),
      boxMesh_(meshes::createBox()) {
    player_ = std::make_unique<Player>(&shipMesh_);
    start(1);
}

glm::vec3 World::backgroundColor() { return glm::vec3(0.02f, 0.02f, 0.07f); }

int World::killsRequired() const {
    return std::min(20, 14 + sector_);   // sektor 1 = 15 wrogów, ... maksymalnie 20
}

float World::enemySpeed() const {
    return kBaseEnemySpeed + kSpeedPerSector * static_cast<float>(sector_ - 1);
}

glm::vec3 World::gridColor() const {
    return kGridColors[static_cast<std::size_t>(sector_ - 1) % kGridColors.size()];
}

void World::start(int sector) {
    score_ = 0;
    lives_ = kStartLives;
    checkpointSector_ = 0;
    beginSector(sector);
}

void World::beginSector(int sector) {
    sector_ = std::max(1, sector);
    killsInSector_ = 0;
    spawnTimer_ = 1.0f;          // chwila spokoju na początku sektora
    entities_.clear();
    player_->reset();
    phase_ = Phase::Playing;
}

void World::completeSector() {
    score_ += kScorePerSector;
    checkpointSector_ = sector_ + 1;    // checkpoint = kolejny, właśnie odblokowany sektor
    entities_.clear();                  // plansza jest sprzątana na czas przerwy
    phase_ = Phase::SectorComplete;
    phaseTimer_ = kSectorCompleteSeconds;
}

void World::update(float dt, const InputState& input) {
    switch (phase_) {
        case Phase::Playing:
            updatePlaying(dt, input);
            break;

        case Phase::SectorComplete:
            // Gracz może się jeszcze ruszać, ale nikt nie strzela i nikt nie leci.
            player_->setMoveInput(input.moveX);
            player_->update(dt);
            grid_.update(dt, enemySpeed());
            phaseTimer_ -= dt;
            if (phaseTimer_ <= 0.0f) {
                beginSector(sector_ + 1);
            }
            break;

        case Phase::GameOver:
            break;   // świat zamrożony do czasu powrotu do menu
    }
}

void World::updatePlaying(float dt, const InputState& input) {
    player_->setMoveInput(input.moveX);
    player_->update(dt);
    if (player_->tryFire(input.fire)) {
        spawnBullet();
    }

    // Nowy wróg co pewien czas (z losowym rozrzutem, żeby rytm nie był mechaniczny).
    spawnTimer_ -= dt;
    if (spawnTimer_ <= 0.0f) {
        spawnEnemy();
        const float interval = std::max(
            kMinSpawnInterval, kBaseSpawnInterval - kSpawnIntervalStep * static_cast<float>(sector_ - 1));
        std::uniform_real_distribution<float> jitter(0.7f, 1.3f);
        spawnTimer_ = interval * jitter(rng_);
    }

    for (auto& entity : entities_) {
        entity->update(dt);
    }

    handleCollisions();
    removeDeadEntities();
    grid_.update(dt, enemySpeed());

    if (lives_ <= 0) {
        phase_ = Phase::GameOver;
    } else if (killsInSector_ >= killsRequired()) {
        completeSector();
    }
}

void World::spawnEnemy() {
    std::uniform_int_distribution<int> lane(0, kLaneCount - 1);
    const float x = static_cast<float>(lane(rng_) - kLaneCount / 2) * GridRenderer::kSpacing;
    entities_.push_back(
        std::make_unique<Enemy>(&enemyMesh_, glm::vec3(x, kEnemyY, kSpawnZ), enemySpeed()));
}

void World::spawnBullet() {
    // Pocisk startuje tuż przed dziobem statku.
    const glm::vec3 muzzle = player_->position() + glm::vec3(0.0f, 0.0f, -1.6f);
    entities_.push_back(std::make_unique<Bullet>(&boxMesh_, muzzle));
}

void World::handleCollisions() {
    // 1. Pocisk trafia wroga: oba znikają, gracz dostaje punkty.
    for (auto& bullet : entities_) {
        if (!bullet->alive() || bullet->type() != Entity::Type::Bullet) continue;

        for (auto& enemy : entities_) {
            if (!enemy->alive() || enemy->type() != Entity::Type::Enemy) continue;

            if (CollisionManager::intersects(*bullet, *enemy)) {
                bullet->kill();
                enemy->kill();
                score_ += kScorePerKill;
                ++killsInSector_;
                break;   // jeden pocisk = jeden zestrzelony wróg
            }
        }
    }

    // 2. Wróg uderza w gracza: traci życie (chyba że jest chwilowo nietykalny).
    if (player_->isInvulnerable()) return;

    for (auto& enemy : entities_) {
        if (!enemy->alive() || enemy->type() != Entity::Type::Enemy) continue;

        if (CollisionManager::intersects(*player_, *enemy)) {
            enemy->kill();
            player_->hit();
            --lives_;
            break;
        }
    }
}

void World::removeDeadEntities() {
    entities_.erase(std::remove_if(entities_.begin(), entities_.end(),
                                   [](const std::unique_ptr<Entity>& e) { return !e->alive(); }),
                    entities_.end());
}

void World::setSceneUniforms(const Shader& shader) const {
    shader.setMat4("uView", camera_.view());
    shader.setMat4("uProjection", camera_.projection());
    shader.setVec3("uFogColor", backgroundColor());
    shader.setFloat("uFogNear", kFogNear);
    shader.setFloat("uFogFar", kFogFar);
}

void World::render(int framebufferWidth, int framebufferHeight) {
    camera_.setAspect(static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight));
    glEnable(GL_DEPTH_TEST);

    // 1. Siatka (linie, jeden kolor)
    flat_.use();
    setSceneUniforms(flat_);
    flat_.setVec3("uColor", gridColor());
    grid_.draw(flat_);

    // 2. Modele z oświetleniem Phonga: statek, wrogowie, pociski
    phong_.use();
    setSceneUniforms(phong_);
    phong_.setVec3("uLightDir", glm::normalize(glm::vec3(-0.4f, 1.0f, 0.6f)));
    phong_.setVec3("uViewPos", camera_.position());

    if (phase_ != Phase::GameOver) {   // po przegranej statek jest zniszczony
        player_->draw(phong_);
    }
    for (const auto& entity : entities_) {
        entity->draw(phong_);
    }
}
