#pragma once

#include "core/Shader.h"

#include <glad/glad.h>

/**
 * @brief Świetlna siatka na płaszczyźnie XZ (Y = 0), po której porusza się statek.
 *
 * Siatka składa się z linii biegnących w głąb sceny ("tory") oraz poprzecznych.
 * Linie poprzeczne przesuwają się w stronę kamery - to daje wrażenie lotu do przodu.
 * Rysowana jest w prawdziwych współrzędnych 3D, więc perspektywa sama zmniejsza ją ku horyzontowi.
 */
class GridRenderer {
public:
    /** @brief Odległość między liniami; wrogowie lecą dokładnie wzdłuż torów (co kSpacing). */
    static constexpr float kSpacing = 2.5f;

    GridRenderer();
    ~GridRenderer();

    GridRenderer(const GridRenderer&) = delete;
    GridRenderer& operator=(const GridRenderer&) = delete;

    /** @param speed prędkość przesuwania linii poprzecznych (jednostki na sekundę) */
    void update(float dt, float speed);

    /** @brief Rysuje siatkę podanym shaderem (flat) - kolor i macierze ustawia wołający. */
    void draw(const Shader& shader) const;

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLsizei lengthwiseVertices_ = 0;  // linie wzdłuż osi Z (stałe)
    GLsizei crosswiseVertices_ = 0;   // linie wzdłuż osi X (przesuwane)
    float scroll_ = 0.0f;
};
