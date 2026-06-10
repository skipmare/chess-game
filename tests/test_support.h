#ifndef CHESS_TEST_SUPPORT_H
#define CHESS_TEST_SUPPORT_H

#include "chess/game.h"

#include <array>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace test {

inline int failures = 0;

inline void check(bool condition, const std::string& description) {
    if (!condition) {
        std::cerr << "FAIL: " << description << '\n';
        ++failures;
    }
}

inline void requireMove(chess::Game& game, const std::string& from, const std::string& to) {
    check(game.makeMove(from, to), "expected legal move " + from + "-" + to);
}

inline void play(chess::Game& game, const std::vector<std::pair<std::string, std::string>>& moves) {
    for (const auto& move : moves) {
        requireMove(game, move.first, move.second);
    }
}

inline bool hasMove(chess::Game& game, const std::string& from, const std::string& to) {
    const auto fromSquare = chess::squareFromAlgebraic(from);
    const auto toSquare = chess::squareFromAlgebraic(to);
    if (!fromSquare || !toSquare) {
        return false;
    }
    const auto moves = game.legalMoves(*fromSquare);
    for (chess::Square move : moves) {
        if (move == *toSquare) {
            return true;
        }
    }
    return false;
}

inline std::string position(chess::Color turn, const std::string& castling, const std::string& enPassant,
                            const std::vector<std::pair<std::string, std::string>>& pieces) {
    std::array<std::string, chess::kBoardSize * chess::kBoardSize> squares;
    squares.fill("..");
    for (const auto& piece : pieces) {
        const auto square = chess::squareFromAlgebraic(piece.first);
        if (square) {
            squares[square->row * chess::kBoardSize + square->col] = piece.second;
        }
    }

    std::string serialized = turn == chess::Color::White ? "w " : "b ";
    serialized += castling.empty() ? "- " : castling + " ";
    serialized += enPassant.empty() ? "- " : enPassant + " ";
    for (const std::string& square : squares) {
        serialized += square + " ";
    }
    return serialized;
}

inline int finish() {
    if (failures == 0) {
        std::cout << "All tests passed.\n";
        return EXIT_SUCCESS;
    }
    std::cerr << failures << " test(s) failed.\n";
    return EXIT_FAILURE;
}

} // namespace test

#endif // CHESS_TEST_SUPPORT_H
