#include "entities/Player.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

namespace {

constexpr float kMaxSpeed = 14.0f;           // maksymalna prędkość boczna (jednostki/s)
constexpr float kResponse = 12.0f;           // jak szybko prędkość dąży do docelowej (większe = ostrzej)
constexpr float kMaxRollDegrees = 20.0f;     // maksymalny przechył przy pełnej prędkości
constexpr float kFireInterval = 0.22f;       // odstęp między strzałami (s)
constexpr float kInvulnerableSeconds = 1.5f; // nietykalność po trafieniu (s)

}  // namespace

Player::Player(const Mesh* mesh)
    : Entity(Type::Player, mesh, glm::vec3(0.0f, 0.35f, 0.0f), glm::vec3(0.45f, 0.3f, 0.6f),
             glm::vec3(0.2f, 0.9f, 1.0f)) {
    // Model jest większy niż hitbox - trafienie liczy się dopiero, gdy wróg wejdzie w sam kadłub.
    visualScale_ = glm::vec3(0.85f, 0.5f, 1.1f);
}

void Player::update(float dt) {
    // Prędkość płynnie zbliża się do docelowej (kierunek * prędkość maksymalna).
    const float targetVelocity = moveInput_ * kMaxSpeed;
    velocityX_ += (targetVelocity - velocityX_) * std::min(1.0f, kResponse * dt);

    position_.x = std::clamp(position_.x + velocityX_ * dt, -kLimitX, kLimitX);

    fireCooldown_ = std::max(0.0f, fireCooldown_ - dt);
    invulnerableTimer_ = std::max(0.0f, invulnerableTimer_ - dt);
}

glm::mat4 Player::modelMatrix() const {
    // Przechył wokół osi Z (osi lotu). Ruch w prawo = obrót zgodnie z ruchem wskazówek zegara
    // (patrząc od tyłu), czyli ujemny kąt.
    const float roll = glm::radians(-velocityX_ / kMaxSpeed * kMaxRollDegrees);
    return glm::translate(glm::mat4(1.0f), position_) *
           glm::rotate(glm::mat4(1.0f), roll, glm::vec3(0.0f, 0.0f, 1.0f)) *
           glm::scale(glm::mat4(1.0f), visualScale_);
}

bool Player::visible() const {
    if (!isInvulnerable()) return true;
    // Migotanie: 10 przełączeń na sekundę.
    return static_cast<int>(invulnerableTimer_ * 10.0f) % 2 == 0;
}

bool Player::tryFire(bool fireHeld) {
    if (!fireHeld || fireCooldown_ > 0.0f) return false;
    fireCooldown_ = kFireInterval;
    return true;
}

void Player::hit() { invulnerableTimer_ = kInvulnerableSeconds; }

void Player::reset() {
    position_.x = 0.0f;
    velocityX_ = 0.0f;
    moveInput_ = 0.0f;
    fireCooldown_ = 0.0f;
    invulnerableTimer_ = 0.0f;
}
