# Architektura Cosmic Plague

Ten dokument tłumaczy, jak działa szkielet gry i jak dodawać do niego nowe rzeczy (wrogów, przeszkody,
ekrany, modele). Kod jest celowo prosty: bez szablonów, bez systemów zdarzeń, bez zewnętrznych silników.
Każdy plik da się wyjaśnić w kilku zdaniach.

## 1. Kto za co odpowiada

| Moduł | Pliki | Odpowiedzialność |
|-------|-------|------------------|
| `core` | `Game`, `Shader` | Okno GLFW, pętla główna, stany (Menu / Playing / GameOver), odczyt klawiszy, zapis checkpointu. Kompilacja shaderów. |
| `world` | `World`, `CollisionManager`, `Checkpoint`, `InputState` | **Cała rozgrywka**: gracz, wrogowie, pociski, sektory, życia, wynik. Nie zna okna ani klawiatury - dostaje `InputState`. |
| `entities` | `Entity`, `Player`, `Enemy`, `Bullet` | Obiekty w świecie. `Entity` to klasa bazowa z wirtualnym `update()`. |
| `render` | `Mesh`, `MeshFactory`, `Camera`, `GridRenderer` | Rysowanie 3D: modele low-poly, kamera (`glm::perspective` + `glm::lookAt`), świetlna siatka. |
| `ui` | `UIRenderer`, `MenuScreen`, `Hud` | Interfejs 2D: tekst, menu główne, pasek wyniku/sektora/żyć. |

Zasada przewodnia: **`World` nie zna GLFW, `Game` nie zna szczegółów encji, a interfejs (`ui`) tylko czyta stan świata.**
Dzięki temu każdy może pracować w swoim module i rzadko edytujemy te same pliki.

## 2. Co dzieje się w jednej klatce

```
Game::run()  - pętla, powtarzana do zamknięcia gry
 |
 |-- glfwPollEvents()
 |     `-- keyCallback -> Game::handleKey()   zdarzenia jednorazowe: wybór w menu, Esc, Enter
 |
 |-- Game::update(dt)                         tylko w stanie Playing
 |     |-- readInput()                        klawisze -> InputState {moveX, fire}
 |     `-- World::update(dt, input)
 |           |-- Player::update, tryFire -> nowy Bullet
 |           |-- co jakiś czas nowy Enemy (losowy tor, z dali)
 |           |-- Entity::update() każdego wroga i pocisku   <- polimorfizm
 |           |-- handleCollisions()         CollisionManager::intersects(a, b)
 |           |-- removeDeadEntities()
 |           `-- koniec sektora? koniec żyć?
 |
 `-- Game::render(time)
       |-- glClear
       |-- World::render()                  siatka (flat shader), potem modele (phong shader)
       `-- UIRenderer                       menu albo HUD - zawsze na wierzchu
```

`dt` to czas poprzedniej klatki w sekundach. Cały ruch to `pozycja += prędkość * dt`, dzięki czemu gra
działa tak samo szybko na każdym komputerze. `Game` ogranicza `dt` do 1/30 s, żeby przeciągnięcie okna
nie "przeskakiwało" gry do przodu.

## 3. Układ współrzędnych

```
            Y (w górę)
            |
            |      -Z  (horyzont, tu pojawiają się wrogowie, z = -90)
            |     /
            |    /     wrogowie lecą w stronę +Z
            |   /
            |  /          gracz: z = 0, porusza się tylko po osi X (od -6 do 6)
            | /
            |/_______ X (w prawo)
          kamera: (0, 5.5, 9), patrzy w dół w głąb sceny
```

- Gra toczy się na płaszczyźnie **XZ** (Y jest stałe). Siatka leży na `Y = 0`.
- Wrogowie lecą wzdłuż **5 torów**: `x = -5, -2.5, 0, 2.5, 5` (`GridRenderer::kSpacing = 2.5`).
- **Kolizje AABB** sprawdzamy tylko na osiach X i Z (`CollisionManager`). Pudełko encji to `halfSize`
  (połowa szerokości, wysokości, głębokości). Model może być większy od pudełka (`visualScale_`) - tak jest u gracza.

## 4. Stany gry

```
 Menu --(START / CONTINUE)--> Playing --(0 żyć)--> GameOver --(Enter)--> Menu
   ^                             |
   `--------------(Esc)----------'
```

Wewnątrz `World` jest drugi, niezależny automat - faza rozgrywki (`World::Phase`):
`Playing` -> (zestrzelono wymaganą liczbę wrogów) -> `SectorComplete` (3 s przerwy, baner) -> kolejny sektor.
Przy `lives == 0` faza zmienia się na `GameOver`.

**Sektory i trudność** (stałe na początku `World.cpp`):
- wymagana liczba zestrzeleń: `min(20, 14 + sektor)`, czyli 15 w sektorze 1,
- prędkość wrogów rośnie o 3 jednostki/s na sektor, odstęp między wrogami maleje,
- siatka zmienia kolor co sektor (tablica `kGridColors`).

**Checkpoint:** po ukończeniu sektora `World` ustawia `checkpointSector()` na numer następnego sektora.
`Game::saveCheckpointIfNew()` zapisuje go do `saves/checkpoint.txt` (tylko gdy postęp jest większy od zapisanego).
Pozycja CONTINUE w menu czyta ten zapis przy starcie gry.

## 5. Przepisy: jak dodać nową rzecz

### 5.1 Nowy typ wroga (np. zygzak)

Wystarczy jedna klasa. Jeśli typ to `Type::Enemy`, kolizje, punkty i licznik zestrzeleń działają **bez zmian**.

```cpp
// src/entities/ZigzagEnemy.h
#pragma once
#include "entities/Entity.h"

/** @brief Wróg lecący zygzakiem. */
class ZigzagEnemy : public Entity {
public:
    ZigzagEnemy(const Mesh* mesh, const glm::vec3& position, float speed);
    void update(float dt) override;
private:
    float speed_;
    float startX_;
    float time_ = 0.0f;
};

// src/entities/ZigzagEnemy.cpp
#include "entities/ZigzagEnemy.h"
#include <cmath>

ZigzagEnemy::ZigzagEnemy(const Mesh* mesh, const glm::vec3& position, float speed)
    : Entity(Type::Enemy, mesh, position, glm::vec3(0.55f), glm::vec3(1.0f, 0.8f, 0.1f)),
      speed_(speed), startX_(position.x) {}

void ZigzagEnemy::update(float dt) {
    time_ += dt;
    position_.z += speed_ * dt;
    position_.x = startX_ + 1.5f * std::sin(time_ * 3.0f);
    if (position_.z > 6.0f) kill();          // minął gracza
}
```

Potem w `World::spawnEnemy()` losujesz, którego wroga stworzyć:
`entities_.push_back(std::make_unique<ZigzagEnemy>(&enemyMesh_, pozycja, enemySpeed()));`
Nie trzeba ruszać `CMakeLists.txt` - nowe pliki `.cpp` są wykrywane automatycznie.

### 5.2 Nowy rodzaj obiektu (np. asteroida, której nie da się zestrzelić)

1. Dodaj wartość do `Entity::Type` w `Entity.h` (np. `Asteroid`).
2. Napisz klasę dziedziczącą po `Entity` (jak wyżej, z `Type::Asteroid`).
3. W `World::handleCollisions()` dopisz regułę: pocisk uderzający w asteroidę znika (`bullet->kill()`),
   a asteroida uderzająca w gracza odbiera życie (jak wróg, ale bez `enemy->kill()`).
4. Spawn: nowa funkcja `spawnAsteroid()` wołana z `updatePlaying()`.

### 5.3 Nowy model 3D

- **Proceduralny:** dopisz funkcję do `render/MeshFactory.cpp` zwracającą `Mesh` (pomocnik `addTriangle` sam liczy normalne).
- **Z pliku `.obj`:** napisz funkcję `Mesh loadObj(const std::string& path)` zwracającą `Mesh` - reszta gry się nie zmieni.
- Dodaj pole `Mesh` w `World.h`, zainicjalizuj w konstruktorze `World`, a encjom przekazuj wskaźnik `&mesh`.
  Encje **nie są właścicielami** modeli, tylko z nich korzystają - jeden model służy wielu wrogom.
- Modele mają rozmiar jednostkowy (do +-1); docelowy rozmiar ustawia skala encji.

### 5.4 Nowy ekran lub stan (np. pauza, opcje)

1. Dodaj wartość do `Game::State`.
2. `Game::handleKey()` - jak ekran reaguje na klawisze (zdarzenia jednorazowe).
3. `Game::update()` - logika ekranu (jeśli ma).
4. `Game::render()` - rysowanie. Wzoruj się na `MenuScreen` (osobna klasa, która dostaje klawisze i umie się narysować).

### 5.5 Zmiana trudności i parametrów

Wszystkie liczby, które warto stroić, są stałymi na górze plików `.cpp`:
`World.cpp` (życia, punkty, prędkości, odstępy), `Player.cpp` (prędkość, przechył, tempo strzelania),
`Bullet.cpp`, `Enemy.cpp`. Funkcje `World::killsRequired()` i `World::enemySpeed()` opisują, jak trudność rośnie z sektorem.

### 5.6 Nowy shader

Plik `.vert`/`.frag` w `assets/shaders/`, obiekt `Shader` w klasie, która go używa. Uniformy ustawiasz **po** `shader.use()`.
Siatka używa `flat.*`, modele `phong.*` (oświetlenie Phonga: ambient + diffuse + specular), interfejs `ui.*`.

## 6. Konwencje

- Zasoby OpenGL (`Mesh`, `Shader`, bufory) tworzymy dopiero **po** utworzeniu okna, a zwalniamy **przed** jego zniszczeniem
  (zobacz destruktor `Game`). Dlatego `World` i `UIRenderer` są w `std::unique_ptr`.
- Stałe "magiczne liczby" trzymamy w anonimowej przestrzeni nazw na górze pliku, z komentarzem co znaczą i w jakich jednostkach.
- Komentarze dokumentujące w stylu Doxygen (`/** @brief ... */`) przy klasach i funkcjach publicznych.
- Kolory interfejsu są dziś wpisane w `MenuScreen::render()` i `Hud.cpp`. Gdy będzie ich więcej, warto wydzielić wspólny plik palety.
- Jedna funkcjonalność = jedna gałąź = jeden Pull Request. Najwięcej konfliktów robią `Game.cpp` i `World.cpp` -
  trzymajcie w nich małe zmiany, a nową logikę wydzielajcie do osobnych klas.

## 7. Znane ograniczenia

- Tekst używa czcionki `stb_easy_font`: tylko ASCII, bez polskich znaków.
- Nie ma dźwięku, pauzy ani zapisu najlepszego wyniku.
- Przy FPS poniżej 30 i sektorach powyżej ok. 12 szybki pocisk może przelecieć przez wroga bez kolizji
  (sprawdzamy położenie co klatkę, a nie tor lotu). Rozwiązanie: dłuższy pocisk albo kolizja po torze (sweep).
- Zapis checkpointu trzyma tylko numer sektora (bez wyniku).

## 8. Pomysły na kolejne zadania (do podziału)

- Loader `.obj` i własne modele statku oraz wrogów.
- Nowe typy wrogów i przeszkody (zygzak, mina, asteroida, wróg wymagający kilku trafień).
- Wybuchy i efekty cząsteczkowe, drżenie kamery przy trafieniu.
- Dźwięk (strzał, wybuch, muzyka).
- Pauza, ekran opcji, tabela najlepszych wyników.
- Boss na końcu sektora.
- Konfiguracja Doxygen i wygenerowana dokumentacja.
