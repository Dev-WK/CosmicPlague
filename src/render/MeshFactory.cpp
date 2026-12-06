#include "render/MeshFactory.h"

#include <glm/glm.hpp>

#include <utility>
#include <vector>

namespace {

/**
 * Dodaje trójkąt z jedną normalną dla całej ściany (cieniowanie płaskie).
 * Kolejność wierzchołków jest poprawiana tak, by normalna zawsze patrzyła
 * na zewnątrz bryły - dzięki temu nie trzeba ręcznie pilnować kierunku obrotu.
 * Działa dla brył wypukłych; center to dowolny punkt wewnątrz bryły.
 */
void addTriangle(std::vector<Vertex>& out, glm::vec3 a, glm::vec3 b, glm::vec3 c,
                 const glm::vec3& center) {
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

/** Dodaje czworokąt jako dwa trójkąty. Wierzchołki a, b, c, d podajemy po obwodzie. */
void addQuad(std::vector<Vertex>& out, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c,
             const glm::vec3& d, const glm::vec3& center) {
    addTriangle(out, a, b, c, center);
    addTriangle(out, a, c, d, center);
}

}  // namespace

namespace meshes {

Mesh createShip() {
    // Cztery punkty: dziób (nose), lewe i prawe skrzydło oraz grzbiet (top) z tyłu.
    // To czworościan, czyli najprostsza bryła 3D: cztery trójkątne ściany.
    const glm::vec3 nose(0.0f, 0.0f, -1.0f);
    const glm::vec3 left(-1.0f, 0.0f, 1.0f);
    const glm::vec3 right(1.0f, 0.0f, 1.0f);
    const glm::vec3 top(0.0f, 0.7f, 0.4f);
    const glm::vec3 center(0.0f, 0.175f, 0.35f);  // punkt wewnątrz bryły (średnia czterech wierzchołków)

    std::vector<Vertex> v;
    addTriangle(v, nose, left, top, center);    // lewa ściana
    addTriangle(v, nose, top, right, center);   // prawa ściana
    addTriangle(v, left, right, top, center);   // tył
    addTriangle(v, nose, right, left, center);  // spód
    return Mesh(v);
}

Mesh createEnemy() {
    // Ośmiościan: sześć wierzchołków na osiach i osiem trójkątnych ścian.
    const glm::vec3 xp(1.0f, 0.0f, 0.0f), xm(-1.0f, 0.0f, 0.0f);
    const glm::vec3 yp(0.0f, 1.0f, 0.0f), ym(0.0f, -1.0f, 0.0f);
    const glm::vec3 zp(0.0f, 0.0f, 1.0f), zm(0.0f, 0.0f, -1.0f);
    const glm::vec3 center(0.0f, 0.0f, 0.0f);

    std::vector<Vertex> v;
    // Górna "piramida" (cztery ściany z wierzchołkiem yp) i dolna (z wierzchołkiem ym).
    addTriangle(v, yp, xp, zp, center);
    addTriangle(v, yp, zp, xm, center);
    addTriangle(v, yp, xm, zm, center);
    addTriangle(v, yp, zm, xp, center);
    addTriangle(v, ym, xp, zp, center);
    addTriangle(v, ym, zp, xm, center);
    addTriangle(v, ym, xm, zm, center);
    addTriangle(v, ym, zm, xp, center);
    return Mesh(v);
}

Mesh createBullet() {
    // Sześcian z ośmiu rogów: a-d to tylna ściana (z = -1), e-h przednia (z = +1).
    const glm::vec3 a(-1.0f, -1.0f, -1.0f), b(1.0f, -1.0f, -1.0f);
    const glm::vec3 c(1.0f, 1.0f, -1.0f), d(-1.0f, 1.0f, -1.0f);
    const glm::vec3 e(-1.0f, -1.0f, 1.0f), f(1.0f, -1.0f, 1.0f);
    const glm::vec3 g(1.0f, 1.0f, 1.0f), h(-1.0f, 1.0f, 1.0f);
    const glm::vec3 center(0.0f, 0.0f, 0.0f);

    std::vector<Vertex> v;
    addQuad(v, a, b, c, d, center);  // tył
    addQuad(v, e, f, g, h, center);  // przód
    addQuad(v, a, b, f, e, center);  // dół
    addQuad(v, d, c, g, h, center);  // góra
    addQuad(v, a, d, h, e, center);  // lewo
    addQuad(v, b, c, g, f, center);  // prawo
    return Mesh(v);
}

}  // namespace meshes
