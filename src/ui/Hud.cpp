#include "ui/Hud.h"

#include "ui/UIRenderer.h"
#include "world/World.h"

#include <glm/glm.hpp>

#include <cstdio>
#include <string>

void drawHud(UIRenderer& ui, const World& world) {
    const float w = static_cast<float>(ui.width());
    const float h = static_cast<float>(ui.height());
    const float u = h / 720.0f;   // UI skaluje się razem z wysokością okna
    const float margin = 24.0f * u;
    const float barScale = 3.0f * u;

    const glm::vec4 cyan(0.00f, 0.95f, 1.00f, 1.0f);
    const glm::vec4 green(0.45f, 1.00f, 0.15f, 1.0f);
    const glm::vec4 dimBlue(0.35f, 0.50f, 0.65f, 1.0f);
    const glm::vec4 red(1.00f, 0.30f, 0.25f, 1.0f);

    // --- pasek u góry: wynik | sektor | życia ---
    char buffer[32];

    std::snprintf(buffer, sizeof(buffer), "SCORE %06d", world.score());
    ui.drawText(buffer, margin, margin, barScale, cyan);

    std::snprintf(buffer, sizeof(buffer), "SECTOR %d", world.sector());
    ui.drawTextCentered(buffer, w * 0.5f, margin, barScale, green);

    std::snprintf(buffer, sizeof(buffer), "LIVES %d", world.lives());
    const std::string lives = buffer;
    ui.drawText(lives, w - margin - ui.textWidth(lives, barScale), margin, barScale,
                world.lives() <= 1 ? red : cyan);

    // --- postęp w sektorze, pod napisem SECTOR ---
    std::snprintf(buffer, sizeof(buffer), "KILLS %d/%d", world.killsInSector(), world.killsRequired());
    ui.drawTextCentered(buffer, w * 0.5f, margin + 40.0f * u, 2.0f * u, dimBlue);

    // --- banery w zależności od fazy gry ---
    if (world.phase() == World::Phase::SectorComplete) {
        std::snprintf(buffer, sizeof(buffer), "SECTOR %d COMPLETE", world.sector());
        ui.drawTextCentered(buffer, w * 0.5f, h * 0.36f, 6.0f * u, green);
        std::snprintf(buffer, sizeof(buffer), "CHECKPOINT: SECTOR %d", world.checkpointSector());
        ui.drawTextCentered(buffer, w * 0.5f, h * 0.36f + 80.0f * u, 3.0f * u, cyan);
    } else if (world.phase() == World::Phase::GameOver) {
        ui.drawTextCentered("GAME OVER", w * 0.5f, h * 0.34f, 8.0f * u, red);
        std::snprintf(buffer, sizeof(buffer), "SCORE %06d", world.score());
        ui.drawTextCentered(buffer, w * 0.5f, h * 0.34f + 110.0f * u, 3.0f * u, cyan);
        ui.drawTextCentered("ENTER - BACK TO MENU", w * 0.5f, h * 0.34f + 170.0f * u, 3.0f * u,
                            dimBlue);
    } else {
        // podpowiedź sterowania (tylko podczas zwykłej rozgrywki)
        ui.drawTextCentered("A/D OR ARROWS - MOVE     SPACE - FIRE     ESC - MENU", w * 0.5f,
                            h - 40.0f * u, 2.0f * u, dimBlue);
    }
}
