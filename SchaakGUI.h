//
// Created by toonc on 12/17/2021.
//

#ifndef SCHAKEN_SCHAAK_GUI_H
#define SCHAKEN_SCHAAK_GUI_H

#include "guicode/ChessWindow.h"
#include "SchaakStuk.h"
#include <QMessageBox>
#include <QAction>

/// @brief Global pointer to the currently selected chess piece in the GUI.
///
/// ⚠️ Having a global here is generally bad design.
/// It would be better to keep this as a member of `SchaakGUI` instead.
static SchaakStuk* selectedPiece = nullptr;

/// @brief Graphical user interface class for the chess game.
///
/// `SchaakGUI` inherits from `ChessWindow` (Qt-based window class).
/// It connects user interaction (mouse clicks, menu actions)
/// with the underlying `Game` logic.
///
/// Responsibilities:
/// - Handle clicks on the board and select/move pieces
/// - Start a new game, load/save a game
/// - Perform undo/redo
/// - React to visualization changes
class SchaakGUI : public ChessWindow {
public:
    /// @brief Constructor: sets up the GUI and initializes the game.
    SchaakGUI();

    /// @brief Refresh the GUI to reflect the current game state.
    ///
    /// Typically called after a move, undo/redo, or new game.
    void update();

private:
    /// @brief The game model containing the chess logic and state.
    Game g;

    /// @brief Handle a click on a board square.
    /// @param x Column index (0–7).
    /// @param y Row index (0–7).
    void clicked(int x, int y) override;

    /// @brief Start a brand new chess game.
    void newGame() override;

    /// @brief Open a saved game from disk.
    void open() override;

    /// @brief Save the current game to disk.
    void save() override;

    /// @brief Undo the last move (if available).
    void undo() override;

    /// @brief Redo the last undone move (if available).
    void redo() override;

    /// @brief Switch between visualization modes (e.g., 2D/3D).
    void visualizationChange() override;
};

#endif // SCHAKEN_SCHAAK_GUI_H
