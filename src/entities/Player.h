#pragma once

#include "entities/Entity.h"

/**
 * @brief Statek gracza: porusza się tylko w poziomie (oś X), przechyla się na zakrętach i strzela na wprost.
 *
 * Sterowanie: World przekazuje kierunek (-1..1) przez setMoveInput(), a ruch jest wygładzany
 * (statek przyspiesza i hamuje płynnie, a nie skokowo). Przechył modelu zależy od prędkości bocznej.
 */
class Player : public Entity {
public:
    /** @brief Statek nie wyleci poza ten zakres (siatka sięga dalej, ale gracz zostaje w polu gry). */
    static constexpr float kLimitX = 6.0f;

    explicit Player(const Mesh* mesh);

    /** @brief Ustawia kierunek ruchu: -1 = lewo, 0 = stój, +1 = prawo. */
    void setMoveInput(float direction) { moveInput_ = direction; }

    void update(float dt) override;
    glm::mat4 modelMatrix() const override;
    bool visible() const override;

    /**
     * @brief Czy w tej klatce statek ma oddać strzał?
     * @param fireHeld czy gracz trzyma klawisz strzału; strzał jest możliwy co kFireInterval sekund
     */
    bool tryFire(bool fireHeld);

    /** @brief Trafienie wroga: statek jest przez chwilę nietykalny (i migocze). */
    void hit();
    bool isInvulnerable() const { return invulnerableTimer_ > 0.0f; }

    /** @brief Wraca na środek toru, zeruje prędkość i nietykalność (początek sektora). */
    void reset();

private:
    float moveInput_ = 0.0f;
    float velocityX_ = 0.0f;
    float fireCooldown_ = 0.0f;
    float invulnerableTimer_ = 0.0f;
};
