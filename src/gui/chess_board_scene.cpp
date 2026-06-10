#include "chess_board_scene.h"

#include <QBrush>
#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsSceneMouseEvent>
#include <QPen>
#include <QPixmap>

#include <algorithm>

ChessBoardScene::ChessBoardScene(QObject* parent) : QGraphicsScene(parent) {
    setSceneRect(0, 0, chess::kBoardSize * kSquareSize, chess::kBoardSize * kSquareSize);
    redraw();
}

bool ChessBoardScene::contains(const std::vector<chess::Square>& squares, chess::Square square) {
    return std::find(squares.begin(), squares.end(), square) != squares.end();
}

void ChessBoardScene::render(const chess::Game& game, std::optional<chess::Square> selected,
                             const std::vector<chess::Square>& legalMoves,
                             const std::vector<chess::Square>& threatenedMoves,
                             const std::vector<chess::Square>& threatenedPieces) {
    for (int row = 0; row < chess::kBoardSize; ++row) {
        for (int col = 0; col < chess::kBoardSize; ++col) {
            const chess::Piece* piece = game.pieceAt({row, col});
            pieces_[row][col] = piece == nullptr ? RenderPiece{} : RenderPiece{piece->type(), piece->color()};
        }
    }
    selected_ = selected;
    legalMoves_ = legalMoves;
    threatenedMoves_ = threatenedMoves;
    threatenedPieces_ = threatenedPieces;
    redraw();
}

QColor ChessBoardScene::squareColor(chess::Square square) const {
    const bool light = square.row % 2 == square.col % 2;
    if (selected_ && *selected_ == square) {
        return light ? QColor(164, 217, 157) : QColor(112, 173, 105);
    }
    if (contains(threatenedMoves_, square)) {
        return light ? QColor(245, 159, 159) : QColor(204, 108, 108);
    }
    if (contains(legalMoves_, square)) {
        return light ? QColor(166, 193, 234) : QColor(111, 143, 193);
    }
    return light ? QColor(240, 217, 181) : QColor(181, 136, 99);
}

QString ChessBoardScene::pieceResource(const RenderPiece& piece) const {
    if (piece.type == chess::PieceType::None) {
        return {};
    }

    QString resource = piece.color == chess::Color::White ? ":/pieces/white-" : ":/pieces/black-";
    switch (piece.type) {
    case chess::PieceType::King:
        resource += "king";
        break;
    case chess::PieceType::Queen:
        resource += "queen";
        break;
    case chess::PieceType::Bishop:
        resource += "bishop";
        break;
    case chess::PieceType::Knight:
        resource += "knight";
        break;
    case chess::PieceType::Rook:
        resource += "rook";
        break;
    case chess::PieceType::Pawn:
        resource += "pawn";
        break;
    case chess::PieceType::None:
        return {};
    }
    return resource + ".svg";
}

void ChessBoardScene::redraw() {
    clear();
    for (int row = 0; row < chess::kBoardSize; ++row) {
        for (int col = 0; col < chess::kBoardSize; ++col) {
            const chess::Square square{row, col};
            const int x = col * kSquareSize;
            const int y = row * kSquareSize;
            addRect(x, y, kSquareSize, kSquareSize, QPen(Qt::NoPen), QBrush(squareColor(square)));

            const QString resource = pieceResource(pieces_[row][col]);
            if (!resource.isEmpty()) {
                auto* item = addPixmap(QPixmap(resource).scaled(kSquareSize, kSquareSize, Qt::KeepAspectRatio,
                                                                Qt::SmoothTransformation));
                item->setPos(x, y);
            }

            if (contains(threatenedPieces_, square)) {
                addEllipse(x + 4, y + 4, kSquareSize - 8, kSquareSize - 8, QPen(QColor(190, 45, 45), 3),
                           QBrush(Qt::NoBrush));
            }
        }
    }
}

void ChessBoardScene::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    const QPointF position = event->scenePos();
    const chess::Square square{
        static_cast<int>(position.y()) / kSquareSize,
        static_cast<int>(position.x()) / kSquareSize,
    };
    if (square.isValid()) {
        emit squareClicked(square);
    }
    QGraphicsScene::mousePressEvent(event);
}
