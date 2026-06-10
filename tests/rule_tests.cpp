#include "test_support.h"

#include <stdexcept>

namespace {

void testAlgebraicSquares() {
    const auto a1 = chess::squareFromAlgebraic("a1");
    const auto h8 = chess::squareFromAlgebraic("H8");
    test::check(a1 && *a1 == chess::Square{7, 0}, "a1 converts to the bottom-left board square");
    test::check(h8 && *h8 == chess::Square{0, 7}, "algebraic files are case-insensitive");
    test::check(chess::algebraicFromSquare({4, 4}) == "e4", "board square converts to e4");
    test::check(!chess::squareFromAlgebraic("i4"), "invalid file is rejected");
}

void testInitialPositionAndTurns() {
    chess::Game game;
    int pieces = 0;
    for (int row = 0; row < chess::kBoardSize; ++row) {
        for (int col = 0; col < chess::kBoardSize; ++col) {
            pieces += game.pieceAt({row, col}) != nullptr;
        }
    }
    test::check(pieces == 32, "initial position contains 32 pieces");
    test::check(game.turn() == chess::Color::White, "white starts");
    test::check(!game.makeMove("e7", "e5"), "black cannot move during white's turn");
    test::requireMove(game, "e2", "e4");
    test::check(game.turn() == chess::Color::Black, "turn changes after a legal move");
    test::check(!game.makeMove("e4", "e5"), "white cannot move twice");
}

void testPieceMovementAndBlocking() {
    chess::Game game;
    test::check(test::hasMove(game, "b1", "a3") && test::hasMove(game, "b1", "c3"),
                "knight can jump from its initial square");
    test::check(!test::hasMove(game, "a1", "a3"), "rook cannot move through its pawn");
    test::check(!test::hasMove(game, "c1", "h6"), "bishop cannot move through its pawn");
    test::check(test::hasMove(game, "a2", "a4"), "pawn can advance two squares from its starting rank");

    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {7, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 4});
    game.placePiece(chess::PieceType::Pawn, chess::Color::White, {0, 0});
    test::check(game.legalMoves({0, 0}).empty(), "pawn on the final rank does not move outside the board");
}

void testChecksPinsAndKingSafety() {
    chess::Game game;
    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {7, 4});
    game.placePiece(chess::PieceType::Rook, chess::Color::White, {6, 4});
    game.placePiece(chess::PieceType::Rook, chess::Color::Black, {0, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 0});
    game.placePiece(chess::PieceType::Knight, chess::Color::Black, {6, 5});
    test::check(!game.makeMove("e2", "f2"), "pinned rook cannot expose its king while capturing");
    test::check(game.pieceAt({6, 5})->type() == chess::PieceType::Knight,
                "failed capture leaves the target on the board");

    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {4, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {4, 5});
    test::check(!test::hasMove(game, "e4", "f4"), "king cannot capture the opposing king");

    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {4, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 0});
    game.placePiece(chess::PieceType::Pawn, chess::Color::Black, {3, 3});
    test::check(game.isInCheck(chess::Color::White), "pawn checks diagonally");

    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {4, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 0});
    game.placePiece(chess::PieceType::Pawn, chess::Color::Black, {3, 4});
    test::check(!game.isInCheck(chess::Color::White), "pawn does not check forward");
}

void testStalemate() {
    chess::Game game;
    game.clear(chess::Color::Black);
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 0});
    game.placePiece(chess::PieceType::King, chess::Color::White, {2, 2});
    game.placePiece(chess::PieceType::Queen, chess::Color::White, {1, 2});
    test::check(game.isStalemate(chess::Color::Black), "classic king-and-queen stalemate is detected");
    test::check(game.positionState() == chess::PositionState::Stalemate, "active position reports stalemate");
}

void testUndoRedoAndBranches() {
    chess::Game game;
    test::play(game, {{"e2", "e4"}, {"e7", "e5"}, {"g1", "f3"}});
    test::check(game.undo() && game.pieceAt(*chess::squareFromAlgebraic("g1")) != nullptr,
                "undo restores the previous position");
    test::check(game.undo() && game.pieceAt(*chess::squareFromAlgebraic("e7")) != nullptr,
                "multiple undo operations are supported");
    test::check(game.redo() && game.pieceAt(*chess::squareFromAlgebraic("e5")) != nullptr,
                "redo reapplies an undone move");
    test::requireMove(game, "d2", "d4");
    test::check(!game.canRedo(), "new move clears the redo branch");

    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {7, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 4});
    game.placePiece(chess::PieceType::Rook, chess::Color::White, {4, 4});
    game.placePiece(chess::PieceType::Knight, chess::Color::Black, {4, 6});
    test::requireMove(game, "e4", "g4");
    test::check(game.undo() && game.pieceAt({4, 6})->type() == chess::PieceType::Knight,
                "undo restores a captured piece");
    test::check(game.redo() && game.pieceAt({4, 6})->type() == chess::PieceType::Rook,
                "redo reapplies a capture");
}

void testSerialization() {
    chess::Game game;
    test::requireMove(game, "e2", "e4");
    const std::string serialized = game.serialize();

    chess::Game loaded;
    loaded.load(serialized);
    test::check(loaded.serialize() == serialized, "save and load preserve the complete position and turn");
    test::check(!loaded.canUndo() && !loaded.canRedo(), "loaded game starts with clean history");

    const std::string beforeInvalidLoad = loaded.serialize();
    bool rejected = false;
    try {
        loaded.load("not a chess position");
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    test::check(rejected, "invalid saved game is rejected");
    test::check(loaded.serialize() == beforeInvalidLoad, "invalid load leaves the current game unchanged");
}

void testCastling() {
    chess::Game game;
    test::play(game, {
                         {"e2", "e4"},
                         {"e7", "e5"},
                         {"g1", "f3"},
                         {"b8", "c6"},
                         {"f1", "e2"},
                         {"g8", "f6"},
                     });
    test::check(test::hasMove(game, "e1", "g1"), "king-side castling is legal after clearing the path");
    test::requireMove(game, "e1", "g1");
    test::check(game.pieceAt(*chess::squareFromAlgebraic("g1"))->type() == chess::PieceType::King,
                "castling moves the king");
    test::check(game.pieceAt(*chess::squareFromAlgebraic("f1"))->type() == chess::PieceType::Rook,
                "castling moves the rook");

    game.undo();
    test::check(game.pieceAt(*chess::squareFromAlgebraic("e1"))->type() == chess::PieceType::King &&
                    game.pieceAt(*chess::squareFromAlgebraic("h1"))->type() == chess::PieceType::Rook,
                "undo restores both castling pieces");
    test::check(test::hasMove(game, "e1", "g1"), "undo restores castling rights");
    test::check(game.redo() &&
                    game.pieceAt(*chess::squareFromAlgebraic("g1"))->type() == chess::PieceType::King,
                "redo reapplies castling");

    chess::Game queenSide;
    queenSide.load(test::position(chess::Color::White, "Q", {}, {{"e1", "Kw"}, {"a1", "Rw"}, {"e8", "Kb"}}));
    test::check(test::hasMove(queenSide, "e1", "c1"), "queen-side castling is supported");

    chess::Game movedKing;
    test::play(movedKing, {
                              {"e2", "e4"},
                              {"a7", "a6"},
                              {"e1", "e2"},
                              {"a6", "a5"},
                              {"e2", "e1"},
                              {"a5", "a4"},
                              {"g1", "f3"},
                              {"b7", "b6"},
                              {"f1", "e2"},
                              {"b6", "b5"},
                          });
    test::check(!test::hasMove(movedKing, "e1", "g1"), "king cannot castle after moving and returning");

    chess::Game throughCheck;
    throughCheck.load(test::position(chess::Color::White, "K", {},
                                     {{"e1", "Kw"}, {"h1", "Rw"}, {"a8", "Kb"}, {"f8", "Rb"}}));
    test::check(!test::hasMove(throughCheck, "e1", "g1"), "king cannot castle through an attacked square");
}

void testEnPassantAndPromotion() {
    chess::Game game;
    test::play(game, {
                         {"e2", "e4"},
                         {"a7", "a6"},
                         {"e4", "e5"},
                         {"d7", "d5"},
                     });
    test::check(test::hasMove(game, "e5", "d6"), "en passant is available immediately");
    test::requireMove(game, "e5", "d6");
    test::check(game.pieceAt(*chess::squareFromAlgebraic("d5")) == nullptr,
                "en passant removes the passed pawn");
    test::check(game.undo() &&
                    game.pieceAt(*chess::squareFromAlgebraic("d5"))->type() == chess::PieceType::Pawn,
                "undo restores an en passant capture");

    chess::Game expiredEnPassant;
    test::play(expiredEnPassant, {
                                     {"e2", "e4"},
                                     {"a7", "a6"},
                                     {"e4", "e5"},
                                     {"d7", "d5"},
                                     {"h2", "h3"},
                                     {"a6", "a5"},
                                 });
    test::check(!test::hasMove(expiredEnPassant, "e5", "d6"), "en passant expires after one reply");

    game.clear();
    game.placePiece(chess::PieceType::King, chess::Color::White, {7, 4});
    game.placePiece(chess::PieceType::King, chess::Color::Black, {0, 4});
    game.placePiece(chess::PieceType::Pawn, chess::Color::White, {1, 0});
    test::requireMove(game, "a7", "a8");
    test::check(game.pieceAt(*chess::squareFromAlgebraic("a8"))->type() == chess::PieceType::Queen,
                "pawn promotes to a queen on the final rank");
    test::check(game.undo() &&
                    game.pieceAt(*chess::squareFromAlgebraic("a7"))->type() == chess::PieceType::Pawn,
                "undo restores a promoted pawn");
    test::check(game.redo() &&
                    game.pieceAt(*chess::squareFromAlgebraic("a8"))->type() == chess::PieceType::Queen,
                "redo reapplies promotion");
}

} // namespace

int main() {
    testAlgebraicSquares();
    testInitialPositionAndTurns();
    testPieceMovementAndBlocking();
    testChecksPinsAndKingSafety();
    testStalemate();
    testUndoRedoAndBranches();
    testSerialization();
    testCastling();
    testEnPassantAndPromotion();
    return test::finish();
}
