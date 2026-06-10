#include "chess/game.h"

#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

namespace chess {

Game::Game() { reset(); }

bool Game::contains(const std::vector<Square>& squares, Square square) {
    return std::find(squares.begin(), squares.end(), square) != squares.end();
}

Piece* Game::createPiece(PieceType type, Color color) {
    std::unique_ptr<Piece> piece;
    switch (type) {
    case PieceType::Pawn:
        piece = std::make_unique<Pawn>(color);
        break;
    case PieceType::Rook:
        piece = std::make_unique<Rook>(color);
        break;
    case PieceType::Knight:
        piece = std::make_unique<Knight>(color);
        break;
    case PieceType::Bishop:
        piece = std::make_unique<Bishop>(color);
        break;
    case PieceType::Queen:
        piece = std::make_unique<Queen>(color);
        break;
    case PieceType::King:
        piece = std::make_unique<King>(color);
        break;
    case PieceType::None:
        return nullptr;
    }

    Piece* result = piece.get();
    pieces_.push_back(std::move(piece));
    return result;
}

void Game::reset() {
    clear();

    for (int col = 0; col < kBoardSize; ++col) {
        placePiece(PieceType::Pawn, Color::Black, {1, col});
        placePiece(PieceType::Pawn, Color::White, {6, col});
    }

    const std::array<PieceType, kBoardSize> backRank = {
        PieceType::Rook, PieceType::Knight, PieceType::Bishop, PieceType::Queen,
        PieceType::King, PieceType::Bishop, PieceType::Knight, PieceType::Rook,
    };
    for (int col = 0; col < kBoardSize; ++col) {
        placePiece(backRank[col], Color::Black, {0, col});
        placePiece(backRank[col], Color::White, {7, col});
    }
    castling_ = {true, true, true, true};
}

void Game::clear(Color turn) {
    board_ = {};
    pieces_.clear();
    undoHistory_.clear();
    redoHistory_.clear();
    turn_ = turn;
    castling_ = {};
    enPassantTarget_.reset();
}

Piece* Game::pieceAt(Square square) { return square.isValid() ? board_[square.row][square.col] : nullptr; }

const Piece* Game::pieceAt(Square square) const {
    return square.isValid() ? board_[square.row][square.col] : nullptr;
}

Piece* Game::placePiece(PieceType type, Color color, Square square) {
    if (!square.isValid()) {
        throw std::out_of_range("Cannot place a piece outside the chessboard");
    }
    Piece* piece = createPiece(type, color);
    board_[square.row][square.col] = piece;
    return piece;
}

Game::Snapshot Game::snapshot() const { return {board_, turn_, castling_, enPassantTarget_}; }

void Game::restore(const Snapshot& state) {
    board_ = state.board;
    turn_ = state.turn;
    castling_ = state.castling;
    enPassantTarget_ = state.enPassantTarget;
}

void Game::disableRookCastlingRight(Square square, Color color) {
    if (color == Color::White && square == Square{7, 0}) {
        castling_.whiteQueenSide = false;
    } else if (color == Color::White && square == Square{7, 7}) {
        castling_.whiteKingSide = false;
    } else if (color == Color::Black && square == Square{0, 0}) {
        castling_.blackQueenSide = false;
    } else if (color == Color::Black && square == Square{0, 7}) {
        castling_.blackKingSide = false;
    }
}

void Game::applyMove(Square from, Square to, bool promotePawn) {
    Piece* movingPiece = pieceAt(from);
    Piece* capturedPiece = pieceAt(to);
    const std::optional<Square> previousEnPassant = enPassantTarget_;
    enPassantTarget_.reset();

    if (movingPiece->type() == PieceType::King) {
        if (movingPiece->color() == Color::White) {
            castling_.whiteKingSide = false;
            castling_.whiteQueenSide = false;
        } else {
            castling_.blackKingSide = false;
            castling_.blackQueenSide = false;
        }

        if (std::abs(to.col - from.col) == 2) {
            const bool kingSide = to.col > from.col;
            const Square rookFrom{from.row, kingSide ? 7 : 0};
            const Square rookTo{from.row, kingSide ? 5 : 3};
            board_[rookTo.row][rookTo.col] = board_[rookFrom.row][rookFrom.col];
            board_[rookFrom.row][rookFrom.col] = nullptr;
        }
    } else if (movingPiece->type() == PieceType::Rook) {
        disableRookCastlingRight(from, movingPiece->color());
    }

    if (capturedPiece != nullptr && capturedPiece->type() == PieceType::Rook) {
        disableRookCastlingRight(to, capturedPiece->color());
    }

    if (movingPiece->type() == PieceType::Pawn && previousEnPassant && to == *previousEnPassant &&
        capturedPiece == nullptr && from.col != to.col) {
        board_[from.row][to.col] = nullptr;
    }

    board_[to.row][to.col] = board_[from.row][from.col];
    board_[from.row][from.col] = nullptr;

    if (movingPiece->type() == PieceType::Pawn && std::abs(to.row - from.row) == 2) {
        enPassantTarget_ = Square{(from.row + to.row) / 2, from.col};
    }
    if (promotePawn && movingPiece->type() == PieceType::Pawn && (to.row == 0 || to.row == 7)) {
        board_[to.row][to.col] = createPiece(PieceType::Queen, movingPiece->color());
    }
}

bool Game::makeMove(Square from, Square to) {
    Piece* piece = pieceAt(from);
    if (piece == nullptr || piece->color() != turn_ || !contains(legalMoves(from), to)) {
        return false;
    }

    undoHistory_.push_back(snapshot());
    redoHistory_.clear();
    applyMove(from, to, true);
    turn_ = opposite(turn_);
    return true;
}

bool Game::makeMove(const std::string& from, const std::string& to) {
    const auto fromSquare = squareFromAlgebraic(from);
    const auto toSquare = squareFromAlgebraic(to);
    return fromSquare && toSquare && makeMove(*fromSquare, *toSquare);
}

std::vector<Square> Game::legalMoves(Square from) {
    Piece* piece = pieceAt(from);
    if (piece == nullptr) {
        return {};
    }

    std::vector<Square> candidates = piece->pseudoLegalMoves(*this, from);
    if (piece->type() == PieceType::Pawn && enPassantTarget_ &&
        std::abs(enPassantTarget_->col - from.col) == 1 &&
        enPassantTarget_->row - from.row == (piece->color() == Color::White ? -1 : 1)) {
        const Piece* passedPawn = pieceAt({from.row, enPassantTarget_->col});
        if (passedPawn != nullptr && passedPawn->type() == PieceType::Pawn &&
            passedPawn->color() != piece->color()) {
            candidates.push_back(*enPassantTarget_);
        }
    }
    if (piece->type() == PieceType::King) {
        if (canCastle(piece->color(), true)) {
            candidates.push_back({from.row, 6});
        }
        if (canCastle(piece->color(), false)) {
            candidates.push_back({from.row, 2});
        }
    }

    std::vector<Square> moves;
    for (Square to : candidates) {
        const Piece* target = pieceAt(to);
        if (target != nullptr && target->type() == PieceType::King) {
            continue;
        }

        const Snapshot before = snapshot();
        applyMove(from, to, false);
        if (!isInCheck(piece->color())) {
            moves.push_back(to);
        }
        restore(before);
    }
    return moves;
}

bool Game::canCastle(Color color, bool kingSide) const {
    const int row = color == Color::White ? 7 : 0;
    const bool hasRight = color == Color::White
                              ? (kingSide ? castling_.whiteKingSide : castling_.whiteQueenSide)
                              : (kingSide ? castling_.blackKingSide : castling_.blackQueenSide);
    if (!hasRight) {
        return false;
    }

    const Piece* king = pieceAt({row, 4});
    const Piece* rook = pieceAt({row, kingSide ? 7 : 0});
    if (king == nullptr || king->type() != PieceType::King || king->color() != color || rook == nullptr ||
        rook->type() != PieceType::Rook || rook->color() != color) {
        return false;
    }

    const std::vector<int> emptyColumns = kingSide ? std::vector<int>{5, 6} : std::vector<int>{1, 2, 3};
    for (int col : emptyColumns) {
        if (pieceAt({row, col}) != nullptr) {
            return false;
        }
    }

    const Color enemy = opposite(color);
    const std::vector<int> safeColumns = kingSide ? std::vector<int>{4, 5, 6} : std::vector<int>{4, 3, 2};
    for (int col : safeColumns) {
        if (isSquareAttacked({row, col}, enemy)) {
            return false;
        }
    }
    return true;
}

Square Game::findKing(Color color) const {
    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            const Piece* piece = board_[row][col];
            if (piece != nullptr && piece->color() == color && piece->type() == PieceType::King) {
                return {row, col};
            }
        }
    }
    return {};
}

bool Game::isSquareAttacked(Square square, Color byColor) const {
    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            const Piece* piece = board_[row][col];
            if (piece != nullptr && piece->color() == byColor &&
                contains(piece->attackSquares(*this, {row, col}), square)) {
                return true;
            }
        }
    }
    return false;
}

bool Game::isInCheck(Color color) {
    const Square king = findKing(color);
    return king.isValid() && isSquareAttacked(king, opposite(color));
}

bool Game::hasLegalMove(Color color) {
    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            Piece* piece = board_[row][col];
            if (piece != nullptr && piece->color() == color && !legalMoves({row, col}).empty()) {
                return true;
            }
        }
    }
    return false;
}

bool Game::isCheckmate(Color color) { return isInCheck(color) && !hasLegalMove(color); }

bool Game::isStalemate(Color color) { return !isInCheck(color) && !hasLegalMove(color); }

PositionState Game::positionState() {
    if (isCheckmate(turn_)) {
        return PositionState::Checkmate;
    }
    if (isStalemate(turn_)) {
        return PositionState::Stalemate;
    }
    if (isInCheck(turn_)) {
        return PositionState::Check;
    }
    return PositionState::Ongoing;
}

std::string Game::statusMessage() {
    const std::string color = turn_ == Color::White ? "White" : "Black";
    switch (positionState()) {
    case PositionState::Check:
        return color + " is in check.";
    case PositionState::Checkmate:
        return color + " is checkmated.";
    case PositionState::Stalemate:
        return color + " is in stalemate.";
    case PositionState::Ongoing:
        return "The game is ongoing.";
    }
    return "The game is ongoing.";
}

bool Game::isGameOver() {
    const PositionState state = positionState();
    return state == PositionState::Checkmate || state == PositionState::Stalemate;
}

bool Game::undo() {
    if (undoHistory_.empty()) {
        return false;
    }
    redoHistory_.push_back(snapshot());
    restore(undoHistory_.back());
    undoHistory_.pop_back();
    return true;
}

bool Game::redo() {
    if (redoHistory_.empty()) {
        return false;
    }
    undoHistory_.push_back(snapshot());
    restore(redoHistory_.back());
    redoHistory_.pop_back();
    return true;
}

std::vector<Square> Game::threatenedMoves(Square from) {
    Piece* piece = pieceAt(from);
    if (piece == nullptr) {
        return {};
    }

    std::vector<Square> threatened;
    for (Square to : legalMoves(from)) {
        const Snapshot before = snapshot();
        applyMove(from, to, false);
        if (isSquareAttacked(to, opposite(piece->color()))) {
            threatened.push_back(to);
        }
        restore(before);
    }
    return threatened;
}

std::vector<Square> Game::threatenedEnemyPieces(Color color) {
    std::vector<Square> threatened;
    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            Piece* piece = board_[row][col];
            if (piece == nullptr || piece->color() != color) {
                continue;
            }
            for (Square move : legalMoves({row, col})) {
                const Piece* target = pieceAt(move);
                if (target != nullptr && target->color() != color && !contains(threatened, move)) {
                    threatened.push_back(move);
                }
            }
        }
    }
    return threatened;
}

std::vector<Square> Game::threatenedFriendlyPieces(Color color) {
    std::vector<Square> threatened;
    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            const Piece* piece = board_[row][col];
            const Square square{row, col};
            if (piece != nullptr && piece->color() == color && isSquareAttacked(square, opposite(color))) {
                threatened.push_back(square);
            }
        }
    }
    return threatened;
}

std::string Game::serialize() const {
    std::ostringstream output;
    std::string rights;
    if (castling_.whiteKingSide)
        rights += 'K';
    if (castling_.whiteQueenSide)
        rights += 'Q';
    if (castling_.blackKingSide)
        rights += 'k';
    if (castling_.blackQueenSide)
        rights += 'q';
    output << (turn_ == Color::White ? "w" : "b") << ' ' << (rights.empty() ? "-" : rights) << ' '
           << (enPassantTarget_ ? algebraicFromSquare(*enPassantTarget_) : "-");
    for (const auto& row : board_) {
        for (const Piece* piece : row) {
            output << ' ' << (piece == nullptr ? ".." : piece->code());
        }
    }
    return output.str();
}

void Game::load(const std::string& serialized) {
    std::istringstream input(serialized);
    std::string turnCode;
    std::string castlingCode;
    std::string enPassantCode;
    input >> turnCode >> castlingCode >> enPassantCode;
    if (turnCode != "w" && turnCode != "b") {
        throw std::invalid_argument("Saved game has an invalid turn");
    }
    if (castlingCode != "-" && castlingCode.find_first_not_of("KQkq") != std::string::npos) {
        throw std::invalid_argument("Saved game has invalid castling rights");
    }
    std::optional<Square> loadedEnPassant;
    if (enPassantCode != "-") {
        loadedEnPassant = squareFromAlgebraic(enPassantCode);
        if (!loadedEnPassant) {
            throw std::invalid_argument("Saved game has an invalid en passant square");
        }
    }

    std::vector<std::string> codes;
    std::string code;
    int whiteKings = 0;
    int blackKings = 0;
    while (input >> code) {
        if (code != ".." && (code.size() != 2 || std::string("PRNBQK").find(code[0]) == std::string::npos ||
                             (code[1] != 'w' && code[1] != 'b'))) {
            throw std::invalid_argument("Saved game contains an invalid piece");
        }
        whiteKings += code == "Kw";
        blackKings += code == "Kb";
        codes.push_back(code);
    }
    if (codes.size() != kBoardSize * kBoardSize) {
        throw std::invalid_argument("Saved game must contain exactly 64 squares");
    }
    if (whiteKings != 1 || blackKings != 1) {
        throw std::invalid_argument("Saved game must contain exactly one king of each color");
    }

    Board loadedBoard{};
    std::vector<std::unique_ptr<Piece>> loadedPieces;
    for (int index = 0; index < static_cast<int>(codes.size()); ++index) {
        const std::string& pieceCode = codes[index];
        if (pieceCode == "..") {
            continue;
        }

        PieceType type = PieceType::None;
        switch (pieceCode[0]) {
        case 'P':
            type = PieceType::Pawn;
            break;
        case 'R':
            type = PieceType::Rook;
            break;
        case 'N':
            type = PieceType::Knight;
            break;
        case 'B':
            type = PieceType::Bishop;
            break;
        case 'Q':
            type = PieceType::Queen;
            break;
        case 'K':
            type = PieceType::King;
            break;
        default:
            break;
        }

        const Color color = pieceCode[1] == 'w' ? Color::White : Color::Black;
        std::unique_ptr<Piece> piece;
        switch (type) {
        case PieceType::Pawn:
            piece = std::make_unique<Pawn>(color);
            break;
        case PieceType::Rook:
            piece = std::make_unique<Rook>(color);
            break;
        case PieceType::Knight:
            piece = std::make_unique<Knight>(color);
            break;
        case PieceType::Bishop:
            piece = std::make_unique<Bishop>(color);
            break;
        case PieceType::Queen:
            piece = std::make_unique<Queen>(color);
            break;
        case PieceType::King:
            piece = std::make_unique<King>(color);
            break;
        case PieceType::None:
            break;
        }
        loadedBoard[index / kBoardSize][index % kBoardSize] = piece.get();
        loadedPieces.push_back(std::move(piece));
    }

    board_ = loadedBoard;
    pieces_ = std::move(loadedPieces);
    turn_ = turnCode == "w" ? Color::White : Color::Black;
    castling_ = {
        castlingCode.find('K') != std::string::npos,
        castlingCode.find('Q') != std::string::npos,
        castlingCode.find('k') != std::string::npos,
        castlingCode.find('q') != std::string::npos,
    };
    enPassantTarget_ = loadedEnPassant;
    undoHistory_.clear();
    redoHistory_.clear();
}

} // namespace chess
