#pragma once

#include "entities/Entity.h"

/**
 * @brief Wykrywanie kolizji algorytmem AABB (Axis-Aligned Bounding Box) na płaszczyźnie XZ.
 *
 * Cała rozgrywka toczy się na jednej wysokości, więc wystarczą dwa wymiary: szerokość (X) i głębokość (Z).
 * Każdy obiekt to prostokąt wyrównany do osi, wokół jego środka.
 */
class CollisionManager {
public:
    /** @brief Czy prostokąty obiektów a i b nachodzą na siebie. */
    static bool intersects(const Entity& a, const Entity& b);
};
