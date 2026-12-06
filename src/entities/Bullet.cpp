#include "entities/Bullet.h"

namespace {

constexpr float kBulletSpeed = 40.0f;  // prędkość pocisku (jednostki/s) - dużo szybciej niż wrogowie
constexpr float kBulletY = 0.35f;      // ta sama wysokość co statek
constexpr float kEndZ = -60.0f;        // dalej pocisk znika (koniec siatki)

}  // namespace

Bullet::Bullet(const Mesh* mesh, float x, float z)
    : Entity(mesh, glm::vec3(x, kBulletY, z), glm::vec3(0.12f, 0.12f, 0.5f),
             glm::vec3(1.0f, 0.9f, 0.2f)) {}

void Bullet::update(float dt) {
    position_.z -= kBulletSpeed * dt;

    if (position_.z < kEndZ) {
        kill();
    }
}
