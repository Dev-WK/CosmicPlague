# Cosmic Plague

Trójwymiarowa gra zręcznościowa typu fixed rail-shooter (współczesna adaptacja *Beamrider*, Activision 1983).
Projekt z przedmiotu *Grafika 3D i Programowanie Kart Graficznych II*.

**Stos:** C++17, CMake, OpenGL 3.3 Core, GLFW, GLAD, GLM, stb.

## Budowanie

Wymagane: kompilator C++17 (GCC, Clang lub MSVC), CMake ≥ 3.16, Git i dostęp do internetu
przy pierwszej konfiguracji (CMake pobiera GLFW i GLM automatycznie).

```bash
cmake -B build
cmake --build build
./build/CosmicPlague          # Windows (MSVC): .\build\Debug\CosmicPlague.exe
```

Wersja zoptymalizowana: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
(w Visual Studio / MSVC: `cmake --build build --config Release`).

**Linux** - GLFW potrzebuje nagłówków X11/Wayland. Ubuntu/Debian:

```bash
sudo apt install build-essential cmake git xorg-dev libgl1-mesa-dev libwayland-dev libxkbcommon-dev
```

## Struktura repozytorium

```
src/
  main.cpp            punkt wejścia
  core/               Game (okno, pętla główna, stany), Shader
  render/             Mesh, MeshFactory (modele low-poly), Camera, GridRenderer (siatka)
  entities/           Entity (klasa bazowa), Player, Enemy, Bullet
  world/              World (rozgrywka, sektory), CollisionManager (AABB), Checkpoint, InputState
  ui/                 UIRenderer (tekst 2D), MenuScreen (menu), Hud (wynik, sektor, życia)
assets/
  shaders/            shadery GLSL (*.vert, *.frag): ui, flat (siatka), phong (modele)
docs/
  ARCHITEKTURA.md     jak działa gra i jak dodawać do niej nowe rzeczy  <-- zacznij tutaj
external/
  glad/               loader OpenGL 3.3 Core (wygenerowany)
  stb/                stb_image.h, stb_easy_font.h
```

Nowe pliki `.cpp` w `src/` są wykrywane przez CMake automatycznie - po dodaniu pliku
wystarczy ponownie uruchomić `cmake -B build` (albo po prostu zbudować projekt).

## Sterowanie

| Gdzie  | Klawisze                                                          |
|--------|-------------------------------------------------------------------|
| Menu   | `W`/`S` lub strzałki - wybór, `Enter`/`Spacja` - zatwierdzenie, `Esc` - wyjście |
| Gra    | `A`/`D` lub strzałki lewo/prawo - ruch, `Spacja` - strzał, `Esc` - menu |
| Game Over | `Enter` - powrót do menu                                       |

Po ukończeniu sektora checkpoint zapisuje się w `saves/checkpoint.txt` (katalog jest w `.gitignore`).
Pozycja CONTINUE w menu wznawia grę od ostatnio odblokowanego sektora.

Tekst interfejsu używa wbudowanej czcionki (`stb_easy_font`) - tylko ASCII, bez polskich znaków.

## Zasady pracy w zespole

- `main` jest zawsze zbudowalny. Pracujemy na gałęziach `feature/<nazwa>` i wciągamy je przez Pull Request.
- Jedna funkcjonalność = jedna gałąź = jeden PR; commity pisane po angielsku w trybie rozkazującym
  (`Add GridRenderer`, `Fix enemy spawn depth`).
- Przed PR-em: projekt buduje się czysto (`cmake --build build`) i da się uruchomić.
- Komentarze dokumentujące w stylu Doxygen (`/** @brief ... */`).
