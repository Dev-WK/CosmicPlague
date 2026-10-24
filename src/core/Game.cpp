#include "core/Game.h"

#include "ui/Hud.h"
#include "ui/UIRenderer.h"
#include "world/Checkpoint.h"
#include "world/World.h"

#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <algorithm>
#include <stdexcept>
#include <string>

#ifndef CP_ASSETS_DIR
#define CP_ASSETS_DIR "assets"
#endif

#ifndef CP_SAVE_DIR
#define CP_SAVE_DIR "saves"
#endif

namespace {

constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;
constexpr const char* kWindowTitle = "Cosmic Plague";

// Przy bardzo długiej klatce (np. przeciągnięcie okna) nie przeskakujemy w czasie -
// pociski mogłyby wtedy "przelecieć" przez wrogów bez kolizji.
constexpr double kMaxFrameTime = 1.0 / 30.0;

const std::string kCheckpointFile = std::string(CP_SAVE_DIR) + "/checkpoint.txt";

}  // namespace

Game::Game() {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);  // wymagane przez macOS dla Core Profile
#endif
    glfwWindowHint(GLFW_SAMPLES, 4);  // MSAA - wygładza linie siatki

    window_ = glfwCreateWindow(kWindowWidth, kWindowHeight, kWindowTitle, nullptr, nullptr);
    if (!window_) {
        glfwTerminate();
        throw std::runtime_error("Failed to create window (OpenGL 3.3 Core is required)");
    }

    try {
        glfwMakeContextCurrent(window_);

        const auto loader = [](const char* name) -> void* {
            return reinterpret_cast<void*>(glfwGetProcAddress(name));
        };
        if (!gladLoadGLLoader(loader)) {
            throw std::runtime_error("Failed to load OpenGL functions (GLAD)");
        }

        glfwSwapInterval(1);  // VSync
        glfwSetWindowUserPointer(window_, this);
        glfwSetKeyCallback(window_, keyCallback);
        glfwSetFramebufferSizeCallback(window_, framebufferSizeCallback);

        int fbWidth = 0;
        int fbHeight = 0;
        glfwGetFramebufferSize(window_, &fbWidth, &fbHeight);
        glViewport(0, 0, fbWidth, fbHeight);
        glEnable(GL_DEPTH_TEST);

        ui_ = std::make_unique<UIRenderer>(CP_ASSETS_DIR);
        world_ = std::make_unique<World>(CP_ASSETS_DIR);
    } catch (...) {
        world_.reset();  // zasoby OpenGL trzeba zwolnić, póki istnieje kontekst
        ui_.reset();
        glfwDestroyWindow(window_);
        glfwTerminate();
        throw;
    }

    lastCheckpointSector_ = checkpoint::load(kCheckpointFile);
    menu_.setContinueSector(lastCheckpointSector_);
}

Game::~Game() {
    world_.reset();  // zasoby OpenGL muszą zostać zwolnione, zanim zniknie kontekst
    ui_.reset();
    if (window_) {
        glfwDestroyWindow(window_);
    }
    glfwTerminate();
}

void Game::run() {
    double previous = glfwGetTime();

    while (state_ != State::Quit && !glfwWindowShouldClose(window_)) {
        glfwPollEvents();

        // Okno zminimalizowane: nie rysujemy i nie mielimy procesora w pustej pętli.
        int fbWidth = 0;
        int fbHeight = 0;
        glfwGetFramebufferSize(window_, &fbWidth, &fbHeight);
        if (fbWidth == 0 || fbHeight == 0) {
            glfwWaitEventsTimeout(0.1);
            previous = glfwGetTime();
            continue;
        }

        const double now = glfwGetTime();
        const double dt = now - previous;
        previous = now;

        update(dt);
        render(now);
        glfwSwapBuffers(window_);
    }
}

void Game::keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game) {
        game->handleKey(key, action);
    }
}

void Game::framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

void Game::handleKey(int key, int action) {
    switch (state_) {
        case State::Menu:
            menu_.onKey(key, action);
            applyMenuAction(menu_.takeAction());
            break;
        case State::Playing:
            // Ruch i strzał czytamy co klatkę w readInput(); tu tylko zdarzenia jednorazowe.
            if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
                returnToMenu();
            }
            break;
        case State::GameOver:
            if (action == GLFW_PRESS && (key == GLFW_KEY_ENTER || key == GLFW_KEY_KP_ENTER ||
                                         key == GLFW_KEY_ESCAPE)) {
                returnToMenu();
            }
            break;
        case State::Quit:
            break;
    }
}

void Game::applyMenuAction(MenuAction action) {
    switch (action) {
        case MenuAction::StartGame:
            startGame(1);
            break;
        case MenuAction::Continue:
            startGame(lastCheckpointSector_);
            break;
        case MenuAction::Quit:
            state_ = State::Quit;
            break;
        case MenuAction::None:
            break;
    }
}

void Game::startGame(int sector) {
    world_->start(sector);
    state_ = State::Playing;
}

void Game::returnToMenu() {
    menu_.setContinueSector(lastCheckpointSector_);  // CONTINUE mogło się właśnie odblokować
    state_ = State::Menu;
}

InputState Game::readInput() const {
    const auto pressed = [this](int key) { return glfwGetKey(window_, key) == GLFW_PRESS; };

    InputState input;
    if (pressed(GLFW_KEY_LEFT) || pressed(GLFW_KEY_A)) input.moveX -= 1.0f;
    if (pressed(GLFW_KEY_RIGHT) || pressed(GLFW_KEY_D)) input.moveX += 1.0f;
    input.fire = pressed(GLFW_KEY_SPACE);
    return input;
}

void Game::saveCheckpointIfNew() {
    // Zapisujemy tylko postęp do przodu - nowa gra od sektora 1 nie kasuje wcześniejszego zapisu.
    if (world_->checkpointSector() > lastCheckpointSector_) {
        lastCheckpointSector_ = world_->checkpointSector();
        checkpoint::save(kCheckpointFile, lastCheckpointSector_);
    }
}

void Game::update(double dt) {
    if (state_ != State::Playing) return;

    world_->update(static_cast<float>(std::min(dt, kMaxFrameTime)), readInput());
    saveCheckpointIfNew();

    if (world_->phase() == World::Phase::GameOver) {
        state_ = State::GameOver;
    }
}

void Game::render(double time) {
    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(window_, &fbWidth, &fbHeight);

    const bool inGame = (state_ == State::Playing || state_ == State::GameOver);

    // W grze tło ma kolor mgły (horyzont), w menu - ciemny granat.
    const glm::vec3 clear = inGame ? World::backgroundColor() : glm::vec3(0.02f, 0.02f, 0.07f);
    glClearColor(clear.r, clear.g, clear.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (inGame) {
        world_->render(fbWidth, fbHeight);   // scena 3D
    }

    // Interfejs zawsze na wierzchu, po scenie 3D.
    ui_->begin(fbWidth, fbHeight);
    if (state_ == State::Menu) {
        menu_.render(*ui_, time);
    } else if (inGame) {
        drawHud(*ui_, *world_);
    }
    ui_->end();
}
