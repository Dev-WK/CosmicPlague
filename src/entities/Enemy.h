#pragma once

#include "entities/Entity.h"

/**
 * @brief Wróg: pojawia się przy horyzoncie i leci prosto na gracza (w stronę +Z).
 *
 * Wróg znika (kill), gdy minie gracza i kamerę. Trafienie pociskiem lub zderzenie ze statkiem
 * oznacza kill() wywołane przez World.
 */
class Enemy : public Entity {
public:
    /** @brief Z, w którym pojawiają się wrogowie (daleko, przy końcu siatki). */
    static constexpr float kStartZ = -60.0f;

    Enemy(const Mesh* mesh, float x, float z, float speed);

    void update(float dt) override;

private:
    float speed_;  // prędkość lotu w stronę gracza (jednostki/s)
};
