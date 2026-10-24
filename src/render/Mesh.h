#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

/** @brief Pojedynczy wierzchołek modelu: pozycja i normalna (normalna jest potrzebna do oświetlenia Phonga). */
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
};

/**
 * @brief Model 3D wgrany na kartę graficzną (VAO + VBO).
 *
 * Model składa się z trójkątów (3 kolejne wierzchołki = 1 trójkąt). Obiekt można
 * przenosić, ale nie kopiować - posiada zasoby OpenGL i zwalnia je w destruktorze.
 * Mesh tworzymy dopiero po zainicjalizowaniu OpenGL (po utworzeniu okna).
 */
class Mesh {
public:
    explicit Mesh(const std::vector<Vertex>& vertices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    /** @brief Rysuje model aktywnym shaderem. */
    void draw() const;

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLsizei vertexCount_ = 0;
};
