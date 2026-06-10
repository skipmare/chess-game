#ifndef CHESS_PIECE_H
#define CHESS_PIECE_H

#include "chess/types.h"

#include <string>
#include <vector>

namespace chess {

class Game;

class Piece {
  public:
    explicit Piece(Color color) : color_(color) {}
    virtual ~Piece() = default;

    Color color() const { return color_; }
    virtual PieceType type() const = 0;
    virtual std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const = 0;
    virtual std::vector<Square> attackSquares(const Game& game, Square from) const = 0;
    std::string code() const;

  private:
    Color color_;
};

class Pawn final : public Piece {
  public:
    using Piece::Piece;
    PieceType type() const override { return PieceType::Pawn; }
    std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const override;
    std::vector<Square> attackSquares(const Game& game, Square from) const override;
};

class Rook final : public Piece {
  public:
    using Piece::Piece;
    PieceType type() const override { return PieceType::Rook; }
    std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const override;
    std::vector<Square> attackSquares(const Game& game, Square from) const override;
};

class Knight final : public Piece {
  public:
    using Piece::Piece;
    PieceType type() const override { return PieceType::Knight; }
    std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const override;
    std::vector<Square> attackSquares(const Game& game, Square from) const override;
};

class Bishop final : public Piece {
  public:
    using Piece::Piece;
    PieceType type() const override { return PieceType::Bishop; }
    std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const override;
    std::vector<Square> attackSquares(const Game& game, Square from) const override;
};

class King final : public Piece {
  public:
    using Piece::Piece;
    PieceType type() const override { return PieceType::King; }
    std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const override;
    std::vector<Square> attackSquares(const Game& game, Square from) const override;
};

class Queen final : public Piece {
  public:
    using Piece::Piece;
    PieceType type() const override { return PieceType::Queen; }
    std::vector<Square> pseudoLegalMoves(const Game& game, Square from) const override;
    std::vector<Square> attackSquares(const Game& game, Square from) const override;
};

} // namespace chess

#endif // CHESS_PIECE_H
