#ifndef CHESS_TYPES_H
#define CHESS_TYPES_H

#include <optional>
#include <string>

namespace chess {

inline constexpr int kBoardSize = 8;

enum class Color { White, Black };
enum class PieceType { King, Queen, Bishop, Knight, Rook, Pawn, None };
enum class PositionState { Ongoing, Check, Checkmate, Stalemate };

struct Square {
    int row = -1;
    int col = -1;

    bool isValid() const { return row >= 0 && row < kBoardSize && col >= 0 && col < kBoardSize; }

    friend bool operator==(const Square& left, const Square& right) {
        return left.row == right.row && left.col == right.col;
    }

    friend bool operator!=(const Square& left, const Square& right) { return !(left == right); }
};

Color opposite(Color color);
std::optional<Square> squareFromAlgebraic(const std::string& notation);
std::string algebraicFromSquare(Square square);

} // namespace chess

#endif // CHESS_TYPES_H
