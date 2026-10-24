#include "render/MeshFactory.h"

#include <utility>

namespace {

using Vertices = std::vector<Vertex>;

/**
 * Dodaje trójkąt z płaską normalną. Parametr center to punkt wewnątrz bryły:
 * jeśli normalna wskazuje do środka, odwracamy kolejność wierzchołków - dzięki temu
 * nie musimy ręcznie pilnować orientacji każdej ściany (działa dla brył wypukłych).
 */
void addTriangle(Vertices& out, glm::vec3 a, glm::vec3 b, glm::vec3 c, const glm::vec3& center) {
    glm::vec3 normal = glm::cross(b - a, c - a);
    const glm::vec3 faceCenter = (a + b + c) / 3.0f;
    if (glm::dot(normal, faceCenter - center) < 0.0f) {
        std::swap(b, c);
        normal = -normal;
    }
    normal = glm::normalize(normal);
    out.push_back({a, normal});
    out.push_back({b, normal});
    out.push_back({c, normal});
}

/** Czworokąt (wierzchołki po kolei po obwodzie) = dwa trójkąty. */
void addQuad(Vertices& out, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c,
             const glm::vec3& d, const glm::vec3& center) {
    addTriangle(out, a, b, c, center);
    addTriangle(out, a, c, d, center);
}

}  // namespace

namespace meshes {

Mesh createShip() {
    // Pięć punktów: dziób, dwa tylne skrzydła, górny i dolny punkt tyłu kadłuba.
    const glm::vec3 nose(0.0f, 0.0f, -1.0f);
    const glm::vec3 left(-1.0f, 0.0f, 1.0f);
    const glm::vec3 right(1.0f, 0.0f, 1.0f);
    const glm::vec3 top(0.0f, 0.45f, 0.6f);
    const glm::vec3 bottom(0.0f, -0.25f, 0.6f);
    const glm::vec3 center(0.0f, 0.05f, 0.25f);

    Vertices v;
    addTriangle(v, nose, left, top, center);       // góra, lewa strona
    addTriangle(v, nose, top, right, center);      // góra, prawa strona
    addTriangle(v, left, right, top, center);      // tył, górna część
    addTriangle(v, nose, bottom, left, center);    // spód, lewa strona
    addTriangle(v, nose, right, bottom, center);   // spód, prawa strona
    addTriangle(v, left, bottom, right, center);   // tył, dolna część
    return Mesh(v);
}

Mesh createEnemy() {
    const glm::vec3 px(1, 0, 0), nx(-1, 0, 0);
    const glm::vec3 py(0, 1, 0), ny(0, -1, 0);
    const glm::vec3 pz(0, 0, 1), nz(0, 0, -1);
    const glm::vec3 center(0.0f);

    // Ośmiościan: każda ściana to jeden wierzchołek z osi X, jeden z Y i jeden z Z.
    Vertices v;
    for (const glm::vec3& x : {px, nx}) {
        for (const glm::vec3& y : {py, ny}) {
            for (const glm::vec3& z : {pz, nz}) {
                addTriangle(v, x, y, z, center);
            }
        }
    }
    return Mesh(v);
}

Mesh createBox() {
    const glm::vec3 center(0.0f);

    Vertices v;
    addQuad(v, {1, -1, -1}, {1, 1, -1}, {1, 1, 1}, {1, -1, 1}, center);      // +X
    addQuad(v, {-1, -1, -1}, {-1, -1, 1}, {-1, 1, 1}, {-1, 1, -1}, center);  // -X
    addQuad(v, {-1, 1, -1}, {-1, 1, 1}, {1, 1, 1}, {1, 1, -1}, center);      // +Y
    addQuad(v, {-1, -1, -1}, {1, -1, -1}, {1, -1, 1}, {-1, -1, 1}, center);  // -Y
    addQuad(v, {-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1}, center);      // +Z
    addQuad(v, {-1, -1, -1}, {-1, 1, -1}, {1, 1, -1}, {1, -1, -1}, center);  // -Z
    return Mesh(v);
}

}  // namespace meshes
