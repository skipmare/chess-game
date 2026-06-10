#include "chess/piece.h"

#include "chess/game.h"

namespace chess {
namespace {

using Directions = std::vector<Square>;

const Directions kRookDirections = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
const Directions kBishopDirections = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
const Directions kQueenDirections = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
const Directions kKnightOffsets = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};
const Directions kKingOffsets = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

std::vector<Square> slidingSquares(const Game& game, const Piece& piece, Square from,
                                   const Directions& directions, bool includeFriendlyBlocker) {
    std::vector<Square> squares;
    for (Square direction : directions) {
        for (int distance = 1; distance < kBoardSize; ++distance) {
            const Square target{from.row + distance * direction.row, from.col + distance * direction.col};
            if (!target.isValid()) {
                break;
            }

            const Piece* occupant = game.pieceAt(target);
            if (occupant == nullptr) {
                squares.push_back(target);
                continue;
            }

            if (includeFriendlyBlocker || occupant->color() != piece.color()) {
                squares.push_back(target);
            }
            break;
        }
    }
    return squares;
}

std::vector<Square> jumpingSquares(const Game& game, const Piece& piece, Square from,
                                   const Directions& offsets, bool includeFriendlySquares) {
    std::vector<Square> squares;
    for (Square offset : offsets) {
        const Square target{from.row + offset.row, from.col + offset.col};
        if (!target.isValid()) {
            continue;
        }

        const Piece* occupant = game.pieceAt(target);
        if (includeFriendlySquares || occupant == nullptr || occupant->color() != piece.color()) {
            squares.push_back(target);
        }
    }
    return squares;
}

char typeCode(PieceType type) {
    switch (type) {
    case PieceType::Pawn:
        return 'P';
    case PieceType::Rook:
        return 'R';
    case PieceType::Knight:
        return 'N';
    case PieceType::Bishop:
        return 'B';
    case PieceType::Queen:
        return 'Q';
    case PieceType::King:
        return 'K';
    case PieceType::None:
        return '.';
    }
    return '.';
}

} // namespace

std::string Piece::code() const {
    return std::string(1, typeCode(type())) + (color() == Color::White ? "w" : "b");
}

std::vector<Square> Pawn::pseudoLegalMoves(const Game& game, Square from) const {
    std::vector<Square> moves;
    const int direction = color() == Color::White ? -1 : 1;
    const int startingRow = color() == Color::White ? 6 : 1;
    const Square forward{from.row + direction, from.col};

    if (!forward.isValid()) {
        return moves;
    }
    if (game.pieceAt(forward) == nullptr) {
        moves.push_back(forward);
        const Square doubleForward{from.row + 2 * direction, from.col};
        if (from.row == startingRow && game.pieceAt(doubleForward) == nullptr) {
            moves.push_back(doubleForward);
        }
    }

    for (Square target : attackSquares(game, from)) {
        const Piece* occupant = game.pieceAt(target);
        if (occupant != nullptr && occupant->color() != color()) {
            moves.push_back(target);
        }
    }
    return moves;
}

std::vector<Square> Pawn::attackSquares(const Game&, Square from) const {
    std::vector<Square> squares;
    const int direction = color() == Color::White ? -1 : 1;
    for (int colOffset : {-1, 1}) {
        const Square target{from.row + direction, from.col + colOffset};
        if (target.isValid()) {
            squares.push_back(target);
        }
    }
    return squares;
}

std::vector<Square> Rook::pseudoLegalMoves(const Game& game, Square from) const {
    return slidingSquares(game, *this, from, kRookDirections, false);
}

std::vector<Square> Rook::attackSquares(const Game& game, Square from) const {
    return slidingSquares(game, *this, from, kRookDirections, true);
}

std::vector<Square> Knight::pseudoLegalMoves(const Game& game, Square from) const {
    return jumpingSquares(game, *this, from, kKnightOffsets, false);
}

std::vector<Square> Knight::attackSquares(const Game& game, Square from) const {
    return jumpingSquares(game, *this, from, kKnightOffsets, true);
}

std::vector<Square> Bishop::pseudoLegalMoves(const Game& game, Square from) const {
    return slidingSquares(game, *this, from, kBishopDirections, false);
}

std::vector<Square> Bishop::attackSquares(const Game& game, Square from) const {
    return slidingSquares(game, *this, from, kBishopDirections, true);
}

std::vector<Square> King::pseudoLegalMoves(const Game& game, Square from) const {
    return jumpingSquares(game, *this, from, kKingOffsets, false);
}

std::vector<Square> King::attackSquares(const Game& game, Square from) const {
    return jumpingSquares(game, *this, from, kKingOffsets, true);
}

std::vector<Square> Queen::pseudoLegalMoves(const Game& game, Square from) const {
    return slidingSquares(game, *this, from, kQueenDirections, false);
}

std::vector<Square> Queen::attackSquares(const Game& game, Square from) const {
    return slidingSquares(game, *this, from, kQueenDirections, true);
}

} // namespace chess
