#include "test_support.h"

namespace {

void assertCheckmate(chess::Game& game, chess::Color loser, const std::string& name) {
    test::check(game.turn() == loser, name + " leaves the losing side to move");
    test::check(game.isInCheck(loser), name + " puts the king in check");
    test::check(game.isCheckmate(loser), name + " is detected as checkmate");
    test::check(game.positionState() == chess::PositionState::Checkmate, name + " reports checkmate status");
    test::check(game.isGameOver(), name + " ends the game");
}

void testFoolsMate() {
    chess::Game game;
    test::play(game, {
                         {"f2", "f3"},
                         {"e7", "e5"},
                         {"g2", "g4"},
                         {"d8", "h4"},
                     });
    assertCheckmate(game, chess::Color::White, "Fool's Mate");
    test::check(!game.makeMove("e2", "e3"), "no legal move can be made after checkmate");
}

void testScholarsMate() {
    chess::Game game;
    test::play(game, {
                         {"e2", "e4"},
                         {"e7", "e5"},
                         {"d1", "h5"},
                         {"b8", "c6"},
                         {"f1", "c4"},
                         {"g8", "f6"},
                         {"h5", "f7"},
                     });
    assertCheckmate(game, chess::Color::Black, "Scholar's Mate");
}

void testLegalsMate() {
    chess::Game game;
    test::play(game, {
                         {"e2", "e4"},
                         {"e7", "e5"},
                         {"g1", "f3"},
                         {"b8", "c6"},
                         {"f1", "c4"},
                         {"d7", "d6"},
                         {"b1", "c3"},
                         {"c8", "g4"},
                         {"f3", "e5"},
                         {"g4", "d1"},
                         {"c4", "f7"},
                         {"e8", "e7"},
                         {"c3", "d5"},
                     });
    assertCheckmate(game, chess::Color::Black, "Legal's Mate");
}

void testUndoFromCheckmate() {
    chess::Game game;
    test::play(game, {
                         {"f2", "f3"},
                         {"e7", "e5"},
                         {"g2", "g4"},
                         {"d8", "h4"},
                     });
    test::check(game.isGameOver(), "position is checkmate before undo");
    test::check(game.undo(), "checkmating move can be undone");
    test::check(!game.isGameOver(), "undo resumes the game");
    test::check(game.redo(), "checkmating move can be redone");
    test::check(game.isCheckmate(chess::Color::White), "redo restores checkmate");
}

void testLongOpeningSequenceStaysLegal() {
    chess::Game game;
    test::play(game, {
                         {"e2", "e4"},
                         {"e7", "e5"},
                         {"g1", "f3"},
                         {"b8", "c6"},
                         {"f1", "b5"},
                         {"a7", "a6"},
                         {"b5", "a4"},
                         {"g8", "f6"},
                         {"e1", "g1"},
                         {"f8", "e7"},
                         {"f1", "e1"},
                         {"b7", "b5"},
                         {"a4", "b3"},
                         {"d7", "d6"},
                         {"c2", "c3"},
                         {"e8", "g8"},
                         {"h2", "h3"},
                         {"c8", "b7"},
                     });
    test::check(game.positionState() == chess::PositionState::Ongoing,
                "long legal opening sequence remains an ongoing game");
}

} // namespace

int main() {
    testFoolsMate();
    testScholarsMate();
    testLegalsMate();
    testUndoFromCheckmate();
    testLongOpeningSequenceStaysLegal();
    return test::finish();
}
