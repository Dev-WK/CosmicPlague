#include "entities/Enemy.h"

#include <glm/gtc/matrix_transform.hpp>

namespace {

constexpr float kSpinSpeed = 120.0f;   // obrót (stopnie/s)
constexpr float kDespawnZ = 6.0f;      // za tą linią wróg minął gracza i znika

}  // namespace

Enemy::Enemy(const Mesh* mesh, const glm::vec3& position, float speed)
    : Entity(Type::Enemy, mesh, position, glm::vec3(0.55f, 0.55f, 0.55f),
             glm::vec3(1.0f, 0.35f, 0.15f)),
      speed_(speed) {
    visualScale_ = glm::vec3(0.75f);   // model nieco większy niż hitbox
}

void Enemy::update(float dt) {
    position_.z += speed_ * dt;   // +Z to kierunek w stronę kamery i gracza
    spinDegrees_ += kSpinSpeed * dt;

    if (position_.z > kDespawnZ) {
        kill();
    }
}

glm::mat4 Enemy::modelMatrix() const {
    return glm::translate(glm::mat4(1.0f), position_) *
           glm::rotate(glm::mat4(1.0f), glm::radians(spinDegrees_), glm::vec3(0.0f, 1.0f, 0.0f)) *
           glm::scale(glm::mat4(1.0f), visualScale_);
}
