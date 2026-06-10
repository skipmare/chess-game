#include "chess/types.h"

#include <cctype>

namespace chess {

Color opposite(Color color) { return color == Color::White ? Color::Black : Color::White; }

std::optional<Square> squareFromAlgebraic(const std::string& notation) {
    if (notation.size() != 2) {
        return std::nullopt;
    }

    const char file = static_cast<char>(std::tolower(static_cast<unsigned char>(notation[0])));
    const char rank = notation[1];
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {
        return std::nullopt;
    }

    return Square{8 - (rank - '0'), file - 'a'};
}

std::string algebraicFromSquare(Square square) {
    if (!square.isValid()) {
        return {};
    }
    return {static_cast<char>('a' + square.col), static_cast<char>('8' - square.row)};
}

} // namespace chess
