#ifndef SCHAAK_GAME_H
#define SCHAAK_GAME_H

#include "SchaakStuk.h"
#include <vector>
#include <stack>

/// @brief Main class representing a chess game.
///
/// Handles the board state, game rules, turn management,
/// and undo/redo functionality.
class Game {
private:
    /// @brief 8x8 chessboard containing pointers to pieces.
    /// nullptr means empty square.
    SchaakStuk* schaakbord[8][8] = {nullptr};

    /// @brief Stack storing board snapshots for undo operations.
    std::stack<SchaakStuk***> undoStack;

    /// @brief Stack storing board snapshots for redo operations.
    std::stack<SchaakStuk***> redoStack;

    /// @brief True if it's White's turn, false for Black.
    bool isWhiteTurn = true;

    /// @brief True if a piece is currently selected.
    bool selected = false;

    /// @brief Flag to indicate if last action was an undo.
    bool performedUndo = false;

    /// @brief Flag to indicate if last action was a redo.
    bool performedRedo = false;

    /// @brief True if the game has ended.
    bool gameover = false;

    /// @brief List of all pieces currently on the board.
    std::vector<SchaakStuk*> allPieces;

public:
    /// @brief Constructor: sets up initial state.
    Game();

    /// @brief Destructor: cleans up any allocated resources.
    ~Game();

    /// @brief Move piece s to row r, column k if legal.
    /// @return true if the move was successful, false otherwise.
    bool move(SchaakStuk* s, int r, int k);

    /// @brief Check if the given color is in check.
    bool schaak(zw kleur);

    /// @brief Check if the given color is in checkmate.
    bool schaakmat(zw kleur);

    /// @brief Check if the given color is in stalemate (pat).
    bool pat(zw kleur);

    /// @brief Initialize the board with the standard chess start position.
    void setStartBord();

    /// @brief Get the piece at a given board position.
    SchaakStuk* getPiece(int r, int k);

    /// @brief Place a piece at a given board position.
    void setPiece(int r, int k, SchaakStuk* s);

    /// @brief Find the row of a given piece.
    int getPieceRow(SchaakStuk* s);

    /// @brief Find the column of a given piece.
    int getPieceCol(SchaakStuk* s);

    /// @brief Return a string describing the game state (turn, status, etc.).
    std::string gameStatus();

    /// @brief Compute all valid moves for the given piece.
    std::vector<std::pair<int, int>> getValidMoves(SchaakStuk* selectedPiece);

    /// @brief Compute all squares threatened by the given piece.
    std::vector<std::pair<int,int>> getThreatpairs(SchaakStuk* selectedPiece);

    /// @brief Compute all squares threatened by pawns.
    std::vector<std::pair<int,int>> getThreatpairs_pawns(SchaakStuk* selectedPiece);

    /// @brief Compute valid "threat moves" for the given piece.
    std::vector<std::pair<int,int>> getValidThreatMoves(SchaakStuk* selectedPiece);

    /// @brief Get all enemy squares threatened by the current player.
    std::vector<std::pair<int,int>> Threatened_Enemy(bool isWhite);

    /// @brief Get all friendly squares under threat.
    std::vector<std::pair<int,int>> Threatening_Friendly(bool isWhite);

    /// @brief Set the active player’s turn.
    void setTurn(bool isWhite);

    /// @brief Get whose turn it is.
    bool getTurn();

    /// @brief Get the undo stack.
    std::stack<SchaakStuk***> getUndoStack();

    /// @brief Get the redo stack.
    std::stack<SchaakStuk***> getRedoStack();

    /// @brief Mark that an undo was performed.
    void setperformedUndo(bool performedUndo);

    /// @brief Mark that a redo was performed.
    void setperformedRedo(bool performedRedo);

    /// @brief Check if last action was undo.
    bool getperformedUndo();

    /// @brief Check if last action was redo.
    bool getperformedRedo();

    /// @brief Undo the last move.
    void undo();

    /// @brief Redo the last undone move.
    void redo();

    /// @brief Print or log the current board state.
    void LogGameBoard();

    /// @brief Start a new game with fresh board.
    void NewGame();

    /// @brief Set whether a piece is selected.
    void setSelected(bool selected);

    /// @brief Check if a piece is selected.
    bool Selected();

    /// @brief Set the game over flag.
    void setGameOver(bool gameover);

    /// @brief Check if the game is over.
    bool GameOver();

    /// @brief Clear undo/redo stacks.
    void clearStacks();

    /// @brief Create a piece object from a string (e.g., "Q" for Queen).
    SchaakStuk* getPiece_from_string(std::string piece);

    /// @brief Remove all pieces from the board.
    void ClearBoardGame();

    /// @brief Fill the board from a debug string (for testing or save/load).
    void debugstringToBoard(std::string debugstring);

private:
    // Hier zet jij jouw datastructuur neer om het bord te bewaren ...
};

#endif //SCHAKEN_GAME_H
