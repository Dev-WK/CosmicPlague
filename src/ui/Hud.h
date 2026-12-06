#pragma once

class UIRenderer;

/**
 * @brief Interfejs podczas gry (HUD): wynik, liczba żyć, podpowiedź sterowania i ekran końca gry.
 *
 * Hud niczego nie liczy - dostaje gotowe liczby od Game (które pobiera je ze świata gry)
 * i tylko je rysuje. Wywołujemy go między UIRenderer::begin() a end().
 */
class Hud {
public:
    /** @brief Pasek na górze ekranu (wynik po lewej, życia po prawej) i podpowiedź sterowania na dole. */
    void render(UIRenderer& ui, int score, int lives) const;

    /** @brief Napis GAME OVER, końcowy wynik i podpowiedź, jak wrócić do menu. */
    void renderGameOver(UIRenderer& ui, int score) const;
};
