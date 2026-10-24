#pragma once

#include <glm/glm.hpp>

/**
 * @brief Kamera 3D: stała pozycja za plecami statku, patrząca w głąb sceny.
 *
 * Kamera nie rusza się w trakcie gry - widok zmienia się tylko przez ruch obiektów.
 * Macierz widoku to glm::lookAt, macierz rzutowania to glm::perspective.
 */
class Camera {
public:
    /** @brief Ustawia proporcje okna (szerokość / wysokość) - wołamy co klatkę, bo okno można zmienić. */
    void setAspect(float aspect) { aspect_ = aspect; }

    glm::mat4 view() const;
    glm::mat4 projection() const;
    const glm::vec3& position() const { return position_; }

private:
    glm::vec3 position_{0.0f, 5.5f, 9.0f};    // nad płaszczyzną XZ, za graczem (gracz stoi w z = 0)
    glm::vec3 target_{0.0f, 0.0f, -12.0f};    // patrzymy w dół, w głąb sceny - im mniejszy kąt, tym "płaższa" perspektywa
    float fovDegrees_ = 55.0f;
    float aspect_ = 16.0f / 9.0f;
    float nearPlane_ = 0.1f;
    float farPlane_ = 150.0f;
};
