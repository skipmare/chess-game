# Chess Game

[![CI](https://github.com/skipmare/chess-game/actions/workflows/ci.yml/badge.svg)](https://github.com/skipmare/chess-game/actions/workflows/ci.yml)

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
cmake --build build --config Release
```

Run `build/chess_game` on single-config generators. With Visual Studio, build
with `--config Release` and run `build/Release/chess_game.exe`.

Common Qt installations can also be discovered by setting `Qt6_DIR` to the
directory containing `Qt6Config.cmake`. If CMake reports that it cannot find
Qt 6, verify that the Qt kit and your C++ compiler target the same platform and
architecture.

## How To Play

1. Click one of the current player's pieces to select it.
2. Blue squares show legal destinations; red squares show threatened moves.
3. Click a highlighted destination to move, or click the selected piece again
   to cancel.

The **View** menu can toggle legal-move hints and threatened-piece indicators.
The **Game** menu provides multi-step undo and redo. Games are saved as portable
`.chess` text files through the **File** menu.

Useful shortcuts follow the standard shortcuts for your operating system:

| Action | Shortcut |
| --- | --- |
| New game | `Ctrl + N` / `Cmd + N` |
| Open | `Ctrl + O` / `Cmd + O` |
| Save | `Ctrl + S` / `Cmd + S` |
| Undo | `Ctrl + Z` / `Cmd + Z` |
| Redo | `Ctrl + Y` / `Cmd + Shift + Z` |
| Quit | `Ctrl + Q` / `Cmd + Q` |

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

## Engine API

The Qt-free `chess_core` target is reusable from another CMake project. Its
public headers live under `include/chess/`; link against `chess_core` and use
`chess::Game` for board state, move validation, history, and serialization.
This is also why the automated test build can run without installing Qt.

## Screenshots

| File menu | Game menu | Visualization menu |
| --- | --- | --- |
| ![File menu](docs/screenshots/file-menu.png) | ![Game menu](docs/screenshots/game-menu.png) | ![Visualization menu](docs/screenshots/view-menu.png) |
