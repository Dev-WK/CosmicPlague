#pragma once

#include <cstddef>
#include <string>
#include <vector>

class UIRenderer;

/** @brief Akcja wybrana przez gracza w menu głównym. */
enum class MenuAction {
    None,       ///< nic nie wybrano
    StartGame,  ///< nowa gra od sektora 1
    Continue,   ///< wznowienie od ostatniego checkpointu
    Quit        ///< wyjście z gry
};

/**
 * @brief Menu główne: START GAME / CONTINUE / QUIT.
 *
 * Klasa nie zna GLFW-owego okna ani stanu gry - dostaje zdarzenia klawiatury
 * przez onKey(), a wybraną akcję oddaje przez takeAction(). Dzięki temu da się
 * ją rozbudować (np. o ekran opcji) bez ruszania pętli głównej.
 *
 * Sterowanie: W/S lub strzałki - wybór, Enter/Spacja - zatwierdzenie, Esc - wyjście.
 */
class MenuScreen {
public:
    MenuScreen();

    /**
     * @brief Włącza pozycję CONTINUE dla zapisanego checkpointu.
     * @param sector numer ostatnio odblokowanego sektora; 0 = brak zapisu (pozycja wyszarzona)
     */
    void setContinueSector(int sector);

    /** @brief Obsługa klawisza (wartości key/action jak w callbacku GLFW). */
    void onKey(int key, int action);

    /** @brief Zwraca wybraną akcję i zeruje ją (kolejne wywołanie zwróci None). */
    MenuAction takeAction();

    /** @brief Rysuje menu. @param time czas w sekundach (do animacji pulsowania). */
    void render(UIRenderer& ui, double time) const;

private:
    struct Item {
        std::string label;
        MenuAction action;
        bool enabled;
    };

    void move(int direction);

    std::vector<Item> items_;
    std::size_t selected_ = 0;
    MenuAction pending_ = MenuAction::None;
};
