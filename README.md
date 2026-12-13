# Sokoban: Win32 Console Engine

A lightweight, zero-dependency implementation of the classic warehouse puzzle game **Sokoban**, built in C++ directly on top of the native Win32 Console API.

## Demo

![Gameplay Preview](demo.png)

## Features

- **Flicker-Free Rendering:** Uses direct Win32 console cursor positioning (`SetConsoleCursorPosition`) to update tiles in place without screen-clear flicker.
- **Decoupled Game State:** Separates static 2D map geometry from dynamic entity coordinate arrays for fast tile and collision checks.
- **Responsive Controls:** Non-blocking single-keystroke input (`_getch`) supporting both `WASD` and multi-byte arrow key scan codes.
- **Synthesized Retro Audio:** Native frequency-modulated sound feedback (`Beep`) for target locks, level resets, and completion fanfares.

## Controls

| Key | Action |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Move Up / Left / Down / Right |
| `Arrow Keys` | Move Up / Left / Down / Right |
| `R` | Restart current level |
| `Q` | Return to main menu |

## Build & Run (Windows)

### Using MinGW (`g++`)
```bash
g++ main.cpp -o sokoban.exe
sokoban.exe
```

### Using Visual Studio / MSVC
```bash
cl main.cpp /Fe:sokoban.exe
sokoban.exe
```

## Project Structure

```text
sokoban-cpp-cli/
├── main.cpp      # Complete game loop, rendering, and collision logic
├── demo.png      # Gameplay preview
└── README.md     # Documentation
```
