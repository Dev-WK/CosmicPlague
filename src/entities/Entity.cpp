#include "entities/Entity.h"

#include <glm/gtc/matrix_transform.hpp>

Entity::Entity(Type type, const Mesh* mesh, const glm::vec3& position, const glm::vec3& halfSize,
               const glm::vec3& color)
    : type_(type),
      mesh_(mesh),
      position_(position),
      halfSize_(halfSize),
      visualScale_(halfSize),
      color_(color) {}

glm::mat4 Entity::modelMatrix() const {
    return glm::translate(glm::mat4(1.0f), position_) * glm::scale(glm::mat4(1.0f), visualScale_);
}

void Entity::draw(const Shader& shader) const {
    if (!visible() || mesh_ == nullptr) return;

    shader.setMat4("uModel", modelMatrix());
    shader.setVec3("uColor", color_);
    shader.setFloat("uGlow", glow_);
    mesh_->draw();
}
