#pragma once

class UIRenderer;
class World;

/**
 * @brief Interfejs podczas rozgrywki: pasek u góry (wynik, sektor, życia), postęp sektora
 * oraz banery "SECTOR COMPLETE" i "GAME OVER".
 *
 * Funkcja tylko czyta stan World i rysuje tekst - nic nie zmienia w grze.
 * Wołaj ją między ui.begin() a ui.end().
 */
void drawHud(UIRenderer& ui, const World& world);
