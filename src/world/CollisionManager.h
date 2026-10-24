#pragma once

#include "entities/Entity.h"

/**
 * @brief Wykrywanie kolizji algorytmem AABB (Axis-Aligned Bounding Box).
 *
 * Każda encja ma prostokątne pudełko równoległe do osi. Ponieważ cała rozgrywka toczy się na jednej
 * płaszczyźnie (Y = const), wystarczy sprawdzić nakładanie się przedziałów na dwóch osiach:
 * szerokości (X) i głębi (Z). Dwa pudełka się zderzają, gdy nakładają się na obu osiach jednocześnie.
 */
class CollisionManager {
public:
    /** @return true, jeśli pudełka encji a i b nakładają się na osiach X i Z */
    static bool intersects(const Entity& a, const Entity& b);
};
