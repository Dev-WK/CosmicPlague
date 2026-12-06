#include "world/World.h"

#include "render/MeshFactory.h"
#include "world/CollisionManager.h"

#include <glad/glad.h>

#include <algorithm>

namespace {

const glm::vec3 kGridColor(0.25f, 1.00f, 0.30f);  // zielona siatka
const glm::vec3 kLightDir(-0.4f, 1.0f, 0.6f);     // kierunek DO światła (z góry, trochę z lewej i z tyłu)

constexpr int kStartLives = 3;           // tyle żyć ma gracz na początku
constexpr int kScorePerEnemy = 100;      // punkty za zestrzelonego wroga
constexpr float kSpawnInterval = 1.0f;   // co ile sekund pojawia się nowy wróg
constexpr float kEnemySpeed = 14.0f;     // prędkość wrogów (jednostki/s)
constexpr float kMuzzleOffset = 1.3f;    // o ile przed statkiem (w stronę -Z) powstaje pocisk

}  // namespace

World::World(const std::string& assetsDir)
    : modelShader_(assetsDir + "/shaders/model.vert", assetsDir + "/shaders/model.frag"),
      flatShader_(assetsDir + "/shaders/flat.vert", assetsDir + "/shaders/flat.frag"),
      shipMesh_(meshes::createShip()),
      enemyMesh_(meshes::createEnemy()),
      bulletMesh_(meshes::createBullet()),
      rng_(std::random_device{}()) {
    player_ = std::make_unique<Player>(&shipMesh_);
    start();
}

void World::start() {
    player_->reset();
    enemies_.clear();
    bullets_.clear();
    score_ = 0;
    lives_ = kStartLives;
    spawnTimer_ = 1.0f;  // pierwszy wróg pojawia się po sekundzie
}

void World::update(float dt, const InputState& input) {
    if (isGameOver()) return;

    grid_.update(dt);

    // Gracz: ruch i strzał.
    player_->setMoveInput(input.moveX);
    player_->update(dt);
    if (input.fire && player_->tryFire()) {
        bullets_.push_back(std::make_unique<Bullet>(&bulletMesh_, player_->position().x,
                                                    player_->position().z - kMuzzleOffset));
    }

    // Nowi wrogowie pojawiają się co kSpawnInterval sekund.
    spawnTimer_ -= dt;
    if (spawnTimer_ <= 0.0f) {
        spawnEnemy();
        spawnTimer_ = kSpawnInterval;
    }

    // Ruch wszystkich obiektów, potem kolizje, na końcu sprzątanie martwych.
    for (auto& enemy : enemies_) enemy->update(dt);
    for (auto& bullet : bullets_) bullet->update(dt);
    handleCollisions();
    removeDead();
}

void World::spawnEnemy() {
    // Losowy tor w zakresie, w którym może poruszać się statek.
    std::uniform_real_distribution<float> lane(-Player::kLimitX, Player::kLimitX);
    enemies_.push_back(std::make_unique<Enemy>(&enemyMesh_, lane(rng_), Enemy::kStartZ, kEnemySpeed));
}

void World::handleCollisions() {
    // Uwaga: dt jest ucinane w Game do 1/30 s, więc pocisk (40 j/s) i wróg (14 j/s) w jednej klatce
    // pokonują razem mniej niż szerokość strefy kolizji i nie "przelatują" przez siebie.
    for (auto& enemy : enemies_) {
        for (auto& bullet : bullets_) {
            if (enemy->isAlive() && bullet->isAlive() && CollisionManager::intersects(*enemy, *bullet)) {
                enemy->kill();
                bullet->kill();
                score_ += kScorePerEnemy;
            }
        }

        // Zderzenie ze statkiem gracza: wróg ginie, gracz traci życie.
        if (enemy->isAlive() && CollisionManager::intersects(*enemy, *player_)) {
            enemy->kill();
            --lives_;
        }
    }
}

void World::removeDead() {
    // Idiom "erase-remove": usuwa z wektora wszystkie obiekty, które nie żyją.
    enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(),
                                  [](const std::unique_ptr<Enemy>& e) { return !e->isAlive(); }),
                   enemies_.end());
    bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(),
                                  [](const std::unique_ptr<Bullet>& b) { return !b->isAlive(); }),
                   bullets_.end());
}

void World::render(int framebufferWidth, int framebufferHeight) {
    camera_.setAspect(static_cast<float>(framebufferWidth) /
                      static_cast<float>(std::max(framebufferHeight, 1)));
    glEnable(GL_DEPTH_TEST);

    // Siatka (shader flat).
    flatShader_.use();
    flatShader_.setMat4("uView", camera_.view());
    flatShader_.setMat4("uProjection", camera_.projection());
    flatShader_.setVec3("uColor", kGridColor);
    grid_.draw(flatShader_);

    // Statek, wrogowie i pociski (shader z oświetleniem).
    modelShader_.use();
    modelShader_.setMat4("uView", camera_.view());
    modelShader_.setMat4("uProjection", camera_.projection());
    modelShader_.setVec3("uLightDir", glm::normalize(kLightDir));
    player_->draw(modelShader_);
    for (const auto& enemy : enemies_) enemy->draw(modelShader_);
    for (const auto& bullet : bullets_) bullet->draw(modelShader_);
}
