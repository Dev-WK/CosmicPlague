#include "world/CollisionManager.h"

#include <cmath>

bool CollisionManager::intersects(const Entity& a, const Entity& b) {
    // Odległość środków w osi X i w osi Z.
    const float dx = std::abs(a.position().x - b.position().x);
    const float dz = std::abs(a.position().z - b.position().z);

    // Prostokąty nachodzą na siebie, gdy w OBU osiach odległość środków
    // jest mniejsza niż suma połówek ich rozmiarów.
    return dx < a.halfWidth() + b.halfWidth() && dz < a.halfDepth() + b.halfDepth();
}
