#pragma once

#include "core/Shader.h"
#include "entities/Entity.h"
#include "entities/Player.h"
#include "render/Camera.h"
#include "render/GridRenderer.h"
#include "render/Mesh.h"
#include "world/InputState.h"

#include <glm/glm.hpp>

#include <memory>
#include <random>
#include <string>
#include <vector>

/**
 * @brief Cała rozgrywka: gracz, wrogowie, pociski, sektory, życia i wynik.
 *
 * World nie zna okna ani klawiatury (dostaje InputState) i nie rysuje interfejsu - tym zajmują się
 * Game i Hud. Dzięki temu logikę gry można rozwijać niezależnie od reszty aplikacji.
 *
 * Przebieg sektora: gracz zestrzeliwuje wymaganą liczbę wrogów -> checkpoint zapisany, krótka przerwa
 * (faza SectorComplete) -> kolejny sektor (inny kolor siatki, szybsi wrogowie). Utrata wszystkich żyć = GameOver.
 *
 * Układ współrzędnych: płaszczyzna gry to XZ (Y = const). Gracz stoi w z = 0, kamera jest za nim (z > 0),
 * wrogowie pojawiają się daleko przed graczem (z < 0) i lecą w stronę +Z.
 */
class World {
public:
    enum class Phase {
        Playing,         ///< zwykła rozgrywka
        SectorComplete,  ///< krótka przerwa po ukończeniu sektora (baner w HUD)
        GameOver         ///< koniec żyć - świat jest zamrożony
    };

    /** @param assetsDir katalog z zasobami (shadery). Wymaga zainicjalizowanego OpenGL. */
    explicit World(const std::string& assetsDir);

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    /** @brief Zaczyna nową rozgrywkę od podanego sektora: zeruje wynik, przywraca życia. */
    void start(int sector);

    /** @brief Jedna klatka logiki. @param dt czas klatki w sekundach (Game ogranicza go do rozsądnej wartości) */
    void update(float dt, const InputState& input);

    /** @brief Rysuje scenę 3D (siatka, statek, wrogowie, pociski). Interfejs (HUD) rysuje Game. */
    void render(int framebufferWidth, int framebufferHeight);

    // --- stan gry odczytywany przez HUD i Game ---
    Phase phase() const { return phase_; }
    int sector() const { return sector_; }
    int score() const { return score_; }
    int lives() const { return lives_; }
    int killsInSector() const { return killsInSector_; }
    int killsRequired() const;
    float enemySpeed() const;

    /** @return numer sektora odblokowanego w tej rozgrywce (0 = jeszcze żaden sektor nie został ukończony) */
    int checkpointSector() const { return checkpointSector_; }

    const Player& player() const { return *player_; }
    const std::vector<std::unique_ptr<Entity>>& entities() const { return entities_; }

    /** @return kolor tła sceny (Game używa go przy czyszczeniu ekranu, shadery jako kolor mgły) */
    static glm::vec3 backgroundColor();

private:
    void beginSector(int sector);
    void completeSector();
    void updatePlaying(float dt, const InputState& input);
    void spawnEnemy();
    void spawnBullet();
    void handleCollisions();
    void removeDeadEntities();
    glm::vec3 gridColor() const;
    void setSceneUniforms(const Shader& shader) const;

    // Zasoby graficzne (World jest ich właścicielem, encje trzymają tylko wskaźniki do modeli)
    Shader phong_;
    Shader flat_;
    Camera camera_;
    GridRenderer grid_;
    Mesh shipMesh_;
    Mesh enemyMesh_;
    Mesh boxMesh_;

    // Obiekty gry
    std::unique_ptr<Player> player_;
    std::vector<std::unique_ptr<Entity>> entities_;   // wrogowie i pociski

    // Stan rozgrywki
    Phase phase_ = Phase::Playing;
    int sector_ = 1;
    int score_ = 0;
    int lives_ = 0;
    int killsInSector_ = 0;
    int checkpointSector_ = 0;
    float spawnTimer_ = 0.0f;
    float phaseTimer_ = 0.0f;

    std::mt19937 rng_{std::random_device{}()};
};
