#pragma once

#include "entities/Entity.h"

/**
 * @brief Statek gracza: porusza się tylko w lewo i w prawo oraz strzela na wprost.
 */
class Player : public Entity {
public:
    /** @brief Statek nie wyjedzie poza ten zakres w osi X. */
    static constexpr float kLimitX = 6.0f;

    explicit Player(const Mesh* mesh);

    /** @brief Kierunek ruchu: -1 = lewo, 0 = stoi, 1 = prawo. Ustawiane co klatkę z klawiatury. */
    void setMoveInput(float direction) { moveInput_ = direction; }

    void update(float dt) override;

    /**
     * @brief Próba strzału. Zwraca true, jeśli od ostatniego strzału minęło dość czasu
     * (wtedy też rozpoczyna nowe odliczanie); World tworzy wtedy pocisk.
     */
    bool tryFire();

    /** @brief Ustawia statek na środku (początek nowej gry). */
    void reset();

private:
    float moveInput_ = 0.0f;
    float fireCooldown_ = 0.0f;  // ile sekund jeszcze trzeba czekać do kolejnego strzału
};
