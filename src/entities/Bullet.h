#pragma once

#include "entities/Entity.h"

/**
 * @brief Pocisk statku gracza: leci prosto przed siebie (w stronę -Z, do horyzontu).
 */
class Bullet : public Entity {
public:
    Bullet(const Mesh* mesh, float x, float z);

    void update(float dt) override;
};
