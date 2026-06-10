# Chess Game

A complete desktop chess game written in C++17 with Qt 6. The repository
contains a reusable chess engine, a thin Qt Widgets interface, full-game
regression tests, and GitHub Actions CI.

![Chess game interface](docs/screenshots/file-menu.png)

## Features

- Legal move validation and turn enforcement
- Check, checkmate, and stalemate detection
- Castling, en passant, and automatic queen promotion
- Multi-step undo and redo, including captures and special moves
- Save/load with turn, castling-right, and en-passant state
- Optional legal-move and threat visualization
- Embedded piece assets, so the executable does not depend on a working directory

## Project Structure

```text
include/chess/        Public chess-engine API
src/core/             Rule and move implementation
src/gui/              Qt board rendering, window, and dialogs
src/app/              Desktop application entry point
tests/                Rule tests and complete game-sequence tests
resources/            Embedded SVG chess pieces
docs/screenshots/     Project screenshots
.github/workflows/    Continuous integration
```

## Build And Run

Requirements:

- CMake 3.16 or newer
- A C++17 compiler
- Qt 6 Core, Gui, and Widgets built for that compiler

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/compiler
cmake --build build
```

Run `build/chess_game` on single-config generators. With Visual Studio, build
with `--config Release` and run `build/Release/chess_game.exe`.

## Tests

The engine tests do not require Qt:

```sh
cmake -S . -B build -DCHESS_BUILD_GUI=OFF
cmake --build build
ctest --test-dir build --output-on-failure
```

`chess_rule_tests` covers movement, pins, king safety, special moves,
serialization, stalemate, and history. `chess_full_game_tests` plays real move
sequences including Fool's Mate, Scholar's Mate, Legal's Mate, and a longer
castled opening.

## Screenshots

| File menu | Game menu | Visualization menu |
| --- | --- | --- |
| ![File menu](docs/screenshots/file-menu.png) | ![Game menu](docs/screenshots/game-menu.png) | ![Visualization menu](docs/screenshots/view-menu.png) |
