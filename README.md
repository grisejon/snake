# 🐍 Snake Game (C11)

A professional implementation of the classic Snake game written in C. The project is built with a modular architecture, utilizing a fixed timestep, an input queue to prevent self-collision (180-degree turns), and strict memory management.

## 🚀 Quick Start

### 1. Install Dependencies
The game requires the **ncurses** library.

**Ubuntu / Debian / Linux Mint / Kali:**
```bash
sudo apt-get update
sudo apt-get install libncurses5-dev libncursesw5-dev


**Fedora / CentOS / RHEL:**
```bash
sudo dnf install ncurses-devel


**Arch Linux / Manjaro:**
```bash
sudo pacman -S ncurses


**macOS:**
```bash
brew install ncurses


### 2. Build and Run
```bash
Build the project
make

Run the game
make run

Run unit tests
make test

Clean build artifacts
make clean


---

## 🎮 Controls
The game supports two control schemes:
- **W, A, S, D** (or uppercase `W, A, S, D`) — snake movement.
- **Arrow Keys** (may not work in some specific terminals due to ncurses limitations; please use WASD).
- **R** — restart the game after a Game Over.
- **Q / ESC** — quit the game.

---

## 🛠 Technical Specifications & Troubleshooting

### ⚙️ Compilation Standard
The project is compiled with maximum strictness flags:
`-std=c11 -Wall -Wextra -Werror -pedantic -Wconversion -Wmissing-prototypes`

If you modify the code, please follow these rules:
1. **Data Types**: Use `size_t` for array sizes and indices to avoid `sign-conversion` errors.
2. **Function Visibility**: All internal functions in `.c` files (especially in tests) must be marked as `static` to avoid the `-Wmissing-prototypes` error.
3. **POSIX Functions**: To ensure the timer works on Linux (`clock_gettime`, `nanosleep`), the macro `#define _POSIX_C_SOURCE 199309L` must be present at the top of the file.

### 🧩 Architectural Decisions
- **Input Queue**: Implements a 2-element circular buffer. This solves the "rapid turn" bug where a player presses two keys faster than a single game tick, which in typical snake games leads to instant self-collision.
- **Rendering**: The game board is shifted by +1 cell on the X and Y axes. This ensures that the border walls do not overlap the internal coordinate `(0,0)`.
- **Memory**: Memory for snake segments is allocated once during world initialization (`BOARD_WIDTH * BOARD_HEIGHT`), eliminating memory fragmentation and `realloc` overhead during gameplay.

## 🧪 Testing
To verify the correctness of the game logic (collisions, growth, initialization), use:
```bash
make test

Tests are executed in an isolated mode without initializing the ncurses terminal.
