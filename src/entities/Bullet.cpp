#include "entities/Bullet.h"

namespace {

constexpr float kSpeed = 45.0f;     // prędkość pocisku (jednostki/s)
constexpr float kDespawnZ = -95.0f; // za tą linią pocisk znika (poza zasięgiem widoczności)

}  // namespace

Bullet::Bullet(const Mesh* mesh, const glm::vec3& position)
    // Pocisk to wydłużony w osi Z sześcian; długość 2.0 (halfSize.z = 1.0) chroni przed
    // "przeskoczeniem" wroga w jednej klatce.
    : Entity(Type::Bullet, mesh, position, glm::vec3(0.12f, 0.12f, 1.0f),
             glm::vec3(1.0f, 1.0f, 1.0f)) {   // biały - widoczny na siatce w każdym kolorze
    glow_ = 1.0f;   // pocisk świeci własnym kolorem, bez cieniowania
}

void Bullet::update(float dt) {
    position_.z -= kSpeed * dt;   // -Z = w głąb sceny, ku horyzontowi

    if (position_.z < kDespawnZ) {
        kill();
    }
}
