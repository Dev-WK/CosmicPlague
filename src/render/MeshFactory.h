#pragma once

#include "render/Mesh.h"

/**
 * @brief Proceduralnie generowane modele low-poly (bez plików .obj).
 *
 * Wszystkie modele mają rozmiar "jednostkowy" (współrzędne do +-1) - docelowy rozmiar
 * w grze ustawia skalowanie w Entity::modelMatrix(). Cieniowanie jest płaskie
 * (każda ściana ma własną normalną), co daje charakterystyczny wygląd low-poly.
 *
 * Wczytywanie z .obj dodamy później - wystarczy funkcja zwracająca Mesh, reszta gry się nie zmieni.
 */
namespace meshes {

/** @brief Statek gracza: spłaszczony klin, dziób skierowany w stronę -Z (w głąb ekranu). */
Mesh createShip();

/** @brief Wróg: ośmiościan o promieniu 1. */
Mesh createEnemy();

/** @brief Sześcian o boku 2 (od -1 do +1). Używany m.in. jako pocisk (po rozciągnięciu). */
Mesh createBox();

}  // namespace meshes
