#pragma once

#include "core/Shader.h"
#include "entities/Bullet.h"
#include "entities/Enemy.h"
#include "entities/Player.h"
#include "render/Camera.h"
#include "render/GridRenderer.h"
#include "render/Mesh.h"
#include "world/InputState.h"

#include <memory>
#include <random>
#include <string>
#include <vector>

/**
 * @brief Świat gry: siatka, kamera, statek, wrogowie, pociski, kolizje, wynik i życia.
 *
 * World nic nie wie o oknie ani o klawiaturze - dostaje tylko InputState i czas dt.
 * Game (okno, pętla główna, ekrany) wywołuje co klatkę update() i render(),
 * a wynik i życia odczytuje przez score() i lives(), żeby narysować interfejs.
 *
 * Zasady: wrogowie nadlatują z horyzontu, gracz strzela na wprost. Trafiony wróg daje punkty,
 * zderzenie wroga ze statkiem odbiera jedno życie. Przy zerze żyć gra się kończy.
 * Sektory i checkpointy to zadanie na kolejne etapy.
 */
class World {
public:
    /** @param assetsDir katalog z zasobami (shadery czytane z <assetsDir>/shaders/) */
    explicit World(const std::string& assetsDir);

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    /** @brief Zaczyna grę od nowa: statek na środku, brak wrogów i pocisków, wynik 0, pełne życia. */
    void start();

    /** @brief Aktualizacja świata o dt sekund. Po końcu gry nic się już nie zmienia. */
    void update(float dt, const InputState& input);

    /** @brief Rysuje scenę 3D (siatka, statek, wrogowie, pociski) do aktualnie aktywnego bufora. */
    void render(int framebufferWidth, int framebufferHeight);

    int score() const { return score_; }
    int lives() const { return lives_; }
    bool isGameOver() const { return lives_ <= 0; }

private:
    void spawnEnemy();
    void handleCollisions();
    void removeDead();

    // Zasoby GPU (kolejność ma znaczenie: shadery i modele powstają przed obiektami).
    Shader modelShader_;  // oświetlone modele
    Shader flatShader_;   // jednokolorowe linie siatki
    Camera camera_;
    GridRenderer grid_;
    Mesh shipMesh_;
    Mesh enemyMesh_;
    Mesh bulletMesh_;

    // Obiekty gry.
    std::unique_ptr<Player> player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
    std::vector<std::unique_ptr<Bullet>> bullets_;

    // Stan rozgrywki.
    float spawnTimer_ = 0.0f;  // czas do pojawienia się kolejnego wroga
    int score_ = 0;
    int lives_ = 0;
    std::mt19937 rng_;  // generator liczb losowych (losowy tor wroga)
};
