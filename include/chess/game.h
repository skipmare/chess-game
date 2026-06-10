#ifndef CHESS_GAME_H
#define CHESS_GAME_H

#include "chess/piece.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace chess {

class Game {
  public:
    Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void reset();
    void clear(Color turn = Color::White);

    Piece* pieceAt(Square square);
    const Piece* pieceAt(Square square) const;
    Piece* placePiece(PieceType type, Color color, Square square);

    Color turn() const { return turn_; }
    bool makeMove(Square from, Square to);
    bool makeMove(const std::string& from, const std::string& to);
    std::vector<Square> legalMoves(Square from);

    bool isInCheck(Color color);
    bool isCheckmate(Color color);
    bool isStalemate(Color color);
    PositionState positionState();
    std::string statusMessage();
    bool isGameOver();

    bool undo();
    bool redo();
    bool canUndo() const { return !undoHistory_.empty(); }
    bool canRedo() const { return !redoHistory_.empty(); }

    std::vector<Square> threatenedMoves(Square from);
    std::vector<Square> threatenedEnemyPieces(Color color);
    std::vector<Square> threatenedFriendlyPieces(Color color);

    std::string serialize() const;
    void load(const std::string& serialized);

  private:
    using Board = std::array<std::array<Piece*, kBoardSize>, kBoardSize>;
    struct CastlingRights {
        bool whiteKingSide = false;
        bool whiteQueenSide = false;
        bool blackKingSide = false;
        bool blackQueenSide = false;
    };
    struct Snapshot {
        Board board{};
        Color turn = Color::White;
        CastlingRights castling{};
        std::optional<Square> enPassantTarget;
    };

    Board board_{};
    std::vector<std::unique_ptr<Piece>> pieces_;
    std::vector<Snapshot> undoHistory_;
    std::vector<Snapshot> redoHistory_;
    Color turn_ = Color::White;
    CastlingRights castling_{};
    std::optional<Square> enPassantTarget_;

    Piece* createPiece(PieceType type, Color color);
    Square findKing(Color color) const;
    bool isSquareAttacked(Square square, Color byColor) const;
    bool hasLegalMove(Color color);
    bool canCastle(Color color, bool kingSide) const;
    void applyMove(Square from, Square to, bool promotePawn);
    void disableRookCastlingRight(Square square, Color color);
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);
    static bool contains(const std::vector<Square>& squares, Square square);
};

} // namespace chess

#endif // CHESS_GAME_H
