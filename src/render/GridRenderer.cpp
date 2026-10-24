#include "render/GridRenderer.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <vector>

namespace {

constexpr float kHalfWidth = 7.5f;   // siatka sięga od x = -7.5 do x = +7.5
constexpr float kNearZ = 10.0f;      // początek siatki (za kamerą, żeby nie było dziury przy brzegu)
constexpr float kFarZ = -100.0f;     // koniec siatki (daleko za linią mgły)
constexpr int kCrossLines = 46;      // tyle linii poprzecznych wystarcza, by pokryć kNearZ..kFarZ

}  // namespace

GridRenderer::GridRenderer() {
    std::vector<glm::vec3> vertices;

    // Linie wzdłuż Z: po jednej na każdy "tor".
    for (float x = -kHalfWidth; x <= kHalfWidth + 0.001f; x += kSpacing) {
        vertices.emplace_back(x, 0.0f, kNearZ);
        vertices.emplace_back(x, 0.0f, kFarZ);
    }
    lengthwiseVertices_ = static_cast<GLsizei>(vertices.size());

    // Linie poprzeczne co kSpacing, od bliska w dal.
    for (int i = 0; i < kCrossLines; ++i) {
        const float z = kNearZ - static_cast<float>(i) * kSpacing;
        vertices.emplace_back(-kHalfWidth, 0.0f, z);
        vertices.emplace_back(kHalfWidth, 0.0f, z);
    }
    crosswiseVertices_ = static_cast<GLsizei>(vertices.size()) - lengthwiseVertices_;

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(glm::vec3)),
                 vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
    glBindVertexArray(0);
}

GridRenderer::~GridRenderer() {
    glDeleteBuffers(1, &vbo_);
    glDeleteVertexArrays(1, &vao_);
}

void GridRenderer::update(float dt, float speed) {
    // Przesuwamy tylko o ułamek odstępu między liniami - pełny odstęp wygląda tak samo jak zero.
    scroll_ = std::fmod(scroll_ + speed * dt, kSpacing);
}

void GridRenderer::draw(const Shader& shader) const {
    glLineWidth(2.0f);  // w Core Profile szerokie linie nie są gwarantowane - najwyżej wyjdzie 1 px
    glBindVertexArray(vao_);

    shader.setMat4("uModel", glm::mat4(1.0f));
    glDrawArrays(GL_LINES, 0, lengthwiseVertices_);

    shader.setMat4("uModel", glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, scroll_)));
    glDrawArrays(GL_LINES, lengthwiseVertices_, crosswiseVertices_);

    glBindVertexArray(0);
}
