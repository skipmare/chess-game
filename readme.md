# ♟️ Schaken — C++/Qt6 Chess

A playable chess game built in **C++17** with **Qt 6**.  
This was my first C++ project — a fun dive into OOP, game logic, and raw pointers.

---

## ✨ Features

- Qt Widgets GUI (interactive board)
- Legal move validation (no self-check)
- Check / checkmate / stalemate detection
- Undo / redo move history
- Save/load via debug string
- All pieces implemented: Pawn, Rook, Knight, Bishop, Queen, King

---

## 📸 Screenshots

> Gameplay & features screenshots 

<p align="center">
  <img src="images/img.png" width="32%" alt="File option">
  <img src="images/img_1.png" width="32%" alt="Game option">
  <img src="images/img_2.png" width="32%" alt="Visualize option">
</p>

---

## 🛠️ Requirements

- **Qt 6** (tested with 6.9.x, MinGW 64-bit on Windows)
- **CMake ≥ 3.16** (already included in this repo, just update the Qt path)
- **C++17** compiler
- (Optional) **CLion** or another IDE with CMake support

---

## ⬇️ Install Qt 6

1. Download the **Qt Online Installer** from the official Qt website.
2. During installation, select:
    - **Qt 6.x** → **MinGW 64-bit** (toolchain that matches your system)
    - **MinGW** under *Qt → Developer and Designer Tools*
3. After install, note the paths, for example:

C:\Qt\6.9.2\mingw_64 and
C:\Qt\Tools\mingw1120_64

---
## Set environment variables

Set the following environment variables to point to your Qt and MinGW installations:
- `QT_PATH` = path to Qt (e.g. `C:\Qt\6.9.2\mingw_64`)
- `MINGW_PATH` = path to MinGW (e.g. `C:\Qt\Tools\mingw1120_64`)

## 🏗️ Build & Run
1. Open a terminal (e.g. Command Prompt or PowerShell).
2. Navigate to the project directory.
3. Create a build directory and navigate into it:
   ```sh
   mkdir build
   cd build
   ```
4. Run CMake to configure the project:
   ```sh
    cmake ..
    ```
5. Build the project:
6. ```sh
   cmake --build . --config Release
   ```
7. Run the executable:
   ```sh
    ./Schaken.exe
    ```
---