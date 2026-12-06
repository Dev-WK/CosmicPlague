#pragma once

#include "core/Shader.h"
#include "render/Mesh.h"

#include <glm/glm.hpp>

/**
 * @brief Klasa bazowa każdego obiektu w grze (statek, wrogowie, pociski).
 *
 * To jest "archetyp" gry: obiekt ma położenie, skalę, kolor, model 3D (Mesh, tylko wskaźnik -
 * właścicielem modeli jest World) oraz wirtualną funkcję update(dt), w której klasa pochodna
 * definiuje swoje zachowanie. Nowe rodzaje obiektów dziedziczą po Entity.
 */
class Entity {
public:
    Entity(const Mesh* mesh, const glm::vec3& position, const glm::vec3& scale, const glm::vec3& color);
    virtual ~Entity() = default;

    /** @brief Aktualizacja zachowania obiektu o dt sekund. */
    virtual void update(float dt) = 0;

    /** @brief Macierz modelu: przesunięcie * skala. Klasy pochodne mogą dołożyć własny obrót (np. przechył statku). */
    virtual glm::mat4 modelMatrix() const;

    /** @brief Rysuje obiekt aktywnym shaderem modelu (ustawia uModel i uColor). */
    void draw(const Shader& shader) const;

    const glm::vec3& position() const { return position_; }

    /** @brief Czy obiekt jest "żywy". Martwe obiekty World usuwa po każdej klatce. */
    bool isAlive() const { return alive_; }
    void kill() { alive_ = false; }

    /**
     * @brief Połowa szerokości (oś X) i połowa głębokości (oś Z) obiektu - dane do kolizji AABB.
     * Model ma rozmiar od -1 do 1, więc połowa rozmiaru obiektu to po prostu skala.
     */
    float halfWidth() const { return scale_.x; }
    float halfDepth() const { return scale_.z; }

protected:
    glm::vec3 position_;
    glm::vec3 scale_;  // skala modelu 3D (model ma rozmiar od -1 do 1, więc skala = połowa rozmiaru)
    glm::vec3 color_;

private:
    const Mesh* mesh_;
    bool alive_ = true;
};
