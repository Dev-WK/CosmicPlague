#pragma once

#include "entities/Entity.h"

/**
 * @brief Wrogi statek: leci z horyzontu prosto w stronę gracza (wzdłuż osi Z) i obraca się wokół własnej osi.
 *
 * Znika, gdy minie gracza. To najprostszy przykład encji - wzorzec do tworzenia nowych typów wrogów
 * (szybsi, zygzakujący, wymagający kilku trafień...).
 */
class Enemy : public Entity {
public:
    /** @param speed prędkość lotu w stronę gracza (jednostki/s); rośnie z numerem sektora */
    Enemy(const Mesh* mesh, const glm::vec3& position, float speed);

    void update(float dt) override;
    glm::mat4 modelMatrix() const override;

private:
    float speed_;
    float spinDegrees_ = 0.0f;
};
