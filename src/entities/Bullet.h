#pragma once

#include "entities/Entity.h"

/**
 * @brief Pocisk gracza: leci prosto przed siebie (w stronę horyzontu) i znika za linią mgły.
 */
class Bullet : public Entity {
public:
    Bullet(const Mesh* mesh, const glm::vec3& position);

    void update(float dt) override;
};
