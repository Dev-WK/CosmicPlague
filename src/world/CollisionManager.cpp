#include "world/CollisionManager.h"

#include <cmath>

bool CollisionManager::intersects(const Entity& a, const Entity& b) {
    // Środki są oddalone o mniej niż suma połówek rozmiarów = przedziały się nakładają.
    const bool overlapX = std::abs(a.position().x - b.position().x) <= a.halfSize().x + b.halfSize().x;
    const bool overlapZ = std::abs(a.position().z - b.position().z) <= a.halfSize().z + b.halfSize().z;
    return overlapX && overlapZ;
}
