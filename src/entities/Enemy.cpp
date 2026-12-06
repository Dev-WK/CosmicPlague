#include "entities/Enemy.h"

namespace {

constexpr float kEnemyY = 0.5f;      // wysokość środka wroga nad siatką
constexpr float kDespawnZ = 7.0f;    // za tą linią wróg jest już za statkiem, tuż przed kamerą

}  // namespace

Enemy::Enemy(const Mesh* mesh, float x, float z, float speed)
    : Entity(mesh, glm::vec3(x, kEnemyY, z), glm::vec3(0.8f, 0.5f, 0.8f),
             glm::vec3(1.0f, 0.25f, 0.35f)),
      speed_(speed) {}

void Enemy::update(float dt) {
    // Ruch: pozycja += prędkość * dt (Z rośnie, czyli wróg zbliża się do kamery).
    position_.z += speed_ * dt;

    if (position_.z > kDespawnZ) {
        kill();
    }
}
