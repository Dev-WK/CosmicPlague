#pragma once

#include "core/Shader.h"
#include "render/Mesh.h"

#include <glm/glm.hpp>

/**
 * @brief Klasa bazowa każdego obiektu w świecie gry (gracz, wróg, pocisk, w przyszłości przeszkody).
 *
 * Każda encja ma pozycję, rozmiar, kolor i model 3D (Mesh). Klasy pochodne zmieniają zachowanie
 * przez wirtualne metody: update() (logika ruchu) i modelMatrix() (np. obrót).
 *
 * Rozmiar halfSize to połowa wymiarów pudełka kolizji (AABB). Model rysujemy w skali visualScale_,
 * która domyślnie jest taka sama (modele z MeshFactory mają rozmiar jednostkowy), ale klasa pochodna
 * może ją powiększyć - hitbox bywa celowo mniejszy od modelu, żeby gra była bardziej wyrozumiała.
 * Kolizje sprawdzamy tylko na osiach X (szerokość) i Z (głębia), bo gra toczy się na jednej płaszczyźnie.
 *
 * Aby dodać nowy rodzaj obiektu: dziedzicz po Entity, zaimplementuj update() - patrz docs/ARCHITEKTURA.md.
 */
class Entity {
public:
    /** @brief Rodzaj encji - używany przy sprawdzaniu, które obiekty mogą się zderzać. */
    enum class Type { Player, Enemy, Bullet };

    Entity(Type type, const Mesh* mesh, const glm::vec3& position, const glm::vec3& halfSize,
           const glm::vec3& color);
    virtual ~Entity() = default;

    /** @brief Logika encji w jednej klatce (ruch, animacja, znikanie). @param dt czas klatki w sekundach */
    virtual void update(float dt) = 0;

    /** @brief Macierz modelu: przesunięcie * (ewentualny obrót) * skala. */
    virtual glm::mat4 modelMatrix() const;

    /** @brief Czy encję rysować w tej klatce (np. migotanie gracza po trafieniu). */
    virtual bool visible() const { return true; }

    /** @brief Rysuje encję podanym shaderem Phonga (macierze widoku i rzutowania ustawia World). */
    void draw(const Shader& shader) const;

    Type type() const { return type_; }
    const glm::vec3& position() const { return position_; }
    const glm::vec3& halfSize() const { return halfSize_; }

    bool alive() const { return alive_; }
    /** @brief Oznacza encję jako martwą - World usunie ją na końcu klatki. */
    void kill() { alive_ = false; }

protected:
    Type type_;
    const Mesh* mesh_;   // nie jest właścicielem - modele należą do World
    glm::vec3 position_;
    glm::vec3 halfSize_;     // połowa wymiarów pudełka kolizji
    glm::vec3 visualScale_;  // skala rysowanego modelu (domyślnie = halfSize_)
    glm::vec3 color_;
    float glow_ = 0.0f;  // 0 = zwykłe oświetlenie, 1 = świeci własnym kolorem
    bool alive_ = true;
};
