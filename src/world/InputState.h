#pragma once

/**
 * @brief Stan sterowania w jednej klatce. Game zamienia klawisze na ten struct,
 * dzięki czemu World nie zna GLFW i nie zależy od konkretnych klawiszy.
 */
struct InputState {
    float moveX = 0.0f;   ///< -1 = w lewo, 0 = bez ruchu, +1 = w prawo
    bool fire = false;    ///< true, gdy gracz trzyma klawisz strzału
};
