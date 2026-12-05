#include "ui/Hud.h"

#include "ui/UIRenderer.h"

#include <glm/glm.hpp>

#include <string>

namespace {

const glm::vec4 kGreen(0.45f, 1.00f, 0.15f, 1.0f);
const glm::vec4 kDimBlue(0.35f, 0.50f, 0.65f, 1.0f);
const glm::vec4 kRed(1.00f, 0.30f, 0.35f, 1.0f);

}  // namespace

void Hud::render(UIRenderer& ui, int score, int lives) const {
    const float w = static_cast<float>(ui.width());
    const float h = static_cast<float>(ui.height());
    const float u = h / 720.0f;  // interfejs skaluje się razem z wysokością okna

    // Górny pasek: wynik po lewej, życia po prawej (prawy napis przesuwamy o jego szerokość).
    const std::string scoreText = "SCORE " + std::to_string(score);
    const std::string livesText = "LIVES " + std::to_string(lives);
    const float scale = 3.0f * u;
    ui.drawText(scoreText, 20.0f * u, 15.0f * u, scale, kGreen);
    ui.drawText(livesText, w - 20.0f * u - ui.textWidth(livesText, scale), 15.0f * u, scale,
                lives <= 1 ? kRed : kGreen);  // ostatnie życie na czerwono

    // Podpowiedź na dole ekranu.
    ui.drawTextCentered("A/D OR ARROWS - MOVE     SPACE - FIRE     ESC - MENU", w * 0.5f,
                        h - 40.0f * u, 2.0f * u, kDimBlue);
}

void Hud::renderGameOver(UIRenderer& ui, int score) const {
    const float w = static_cast<float>(ui.width());
    const float h = static_cast<float>(ui.height());
    const float u = h / 720.0f;
    const float cx = w * 0.5f;

    ui.drawTextCentered("GAME OVER", cx, h * 0.30f, 8.0f * u, kRed);
    ui.drawTextCentered("SCORE " + std::to_string(score), cx, h * 0.48f, 4.0f * u, kGreen);
    ui.drawTextCentered("ENTER - MENU", cx, h * 0.62f, 3.0f * u, kDimBlue);
}
