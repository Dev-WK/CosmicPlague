#include "ui/MenuScreen.h"

#include "ui/UIRenderer.h"

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <algorithm>
#include <cmath>

namespace {

constexpr std::size_t kContinueIndex = 1;

}  // namespace

MenuScreen::MenuScreen()
    : items_{{"START GAME", MenuAction::StartGame, true},
             {"CONTINUE", MenuAction::Continue, false},
             {"QUIT", MenuAction::Quit, true}} {}

void MenuScreen::setContinueSector(int sector) {
    Item& item = items_[kContinueIndex];
    item.enabled = sector > 0;
    item.label = item.enabled ? "CONTINUE - SECTOR " + std::to_string(sector) : "CONTINUE";
}

void MenuScreen::onKey(int key, int action) {
    if (action == GLFW_RELEASE) return;

    switch (key) {
        case GLFW_KEY_UP:
        case GLFW_KEY_W:
            move(-1);
            break;
        case GLFW_KEY_DOWN:
        case GLFW_KEY_S:
            move(+1);
            break;
        case GLFW_KEY_ENTER:
        case GLFW_KEY_KP_ENTER:
        case GLFW_KEY_SPACE:
            if (action == GLFW_PRESS) {
                pending_ = items_[selected_].action;
            }
            break;
        case GLFW_KEY_ESCAPE:
            if (action == GLFW_PRESS) {
                pending_ = MenuAction::Quit;
            }
            break;
        default:
            break;
    }
}

MenuAction MenuScreen::takeAction() {
    const MenuAction action = pending_;
    pending_ = MenuAction::None;
    return action;
}

void MenuScreen::move(int direction) {
    const int count = static_cast<int>(items_.size());
    int index = static_cast<int>(selected_);
    for (int step = 0; step < count; ++step) {
        index = (index + direction + count) % count;
        if (items_[static_cast<std::size_t>(index)].enabled) {
            selected_ = static_cast<std::size_t>(index);
            return;
        }
    }
}

void MenuScreen::render(UIRenderer& ui, double time) const {
    const float w = static_cast<float>(ui.width());
    const float h = static_cast<float>(ui.height());
    const float u = h / 720.0f;  // UI skaluje się razem z wysokością okna
    const float cx = w * 0.5f;

    const glm::vec4 neonCyan(0.00f, 0.95f, 1.00f, 1.0f);
    const glm::vec4 neonGreen(0.45f, 1.00f, 0.15f, 1.0f);   // zaznaczona pozycja menu
    const glm::vec4 darkGreen(0.05f, 0.45f, 0.15f, 1.0f);   // cień tytułu
    const glm::vec4 dimBlue(0.35f, 0.50f, 0.65f, 1.0f);
    const glm::vec4 disabledGray(0.25f, 0.27f, 0.32f, 1.0f);

    // Tytuł: ciemnozielony "cień" pod cyjanowym napisem daje retro wygląd.
    const std::string title = "COSMIC PLAGUE";
    const float titleScale = std::min(8.0f * u, 0.9f * w / ui.textWidth(title, 1.0f));
    const float titleY = h * 0.16f;
    ui.drawTextCentered(title, cx + 4.0f * u, titleY + 4.0f * u, titleScale, darkGreen);
    ui.drawTextCentered(title, cx, titleY, titleScale, neonCyan);

    // Pozycje menu
    const float itemScale = 4.0f * u;
    const float itemStep = 80.0f * u;
    float y = h * 0.44f;
    const float pulse = 0.75f + 0.25f * static_cast<float>(std::sin(time * 5.0));

    for (std::size_t i = 0; i < items_.size(); ++i) {
        const Item& item = items_[i];
        const bool selected = (i == selected_);

        glm::vec4 color = dimBlue;
        std::string text = item.label;
        if (!item.enabled) {
            color = disabledGray;
        } else if (selected) {
            color = glm::vec4(neonGreen.r, neonGreen.g, neonGreen.b, pulse);
            text = "> " + item.label + " <";
        }
        ui.drawTextCentered(text, cx, y, itemScale, color);
        y += itemStep;
    }

    // Podpowiedź sterowania
    ui.drawTextCentered("W/S OR ARROWS - SELECT     ENTER - CONFIRM     ESC - QUIT", cx,
                        h - 50.0f * u, 2.0f * u, dimBlue);
}
