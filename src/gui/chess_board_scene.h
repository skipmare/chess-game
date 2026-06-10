#ifndef CHESS_BOARD_SCENE_H
#define CHESS_BOARD_SCENE_H

#include "chess/game.h"

#include <QGraphicsScene>

#include <array>
#include <optional>
#include <vector>

class QGraphicsSceneMouseEvent;

class ChessBoardScene final : public QGraphicsScene {
    Q_OBJECT

  public:
    explicit ChessBoardScene(QObject* parent = nullptr);

    void render(const chess::Game& game, std::optional<chess::Square> selected,
                const std::vector<chess::Square>& legalMoves,
                const std::vector<chess::Square>& threatenedMoves,
                const std::vector<chess::Square>& threatenedPieces);

  signals:
    void squareClicked(chess::Square square);

  protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

  private:
    struct RenderPiece {
        chess::PieceType type = chess::PieceType::None;
        chess::Color color = chess::Color::White;
    };

    static constexpr int kSquareSize = 56;

    std::array<std::array<RenderPiece, chess::kBoardSize>, chess::kBoardSize> pieces_{};
    std::optional<chess::Square> selected_;
    std::vector<chess::Square> legalMoves_;
    std::vector<chess::Square> threatenedMoves_;
    std::vector<chess::Square> threatenedPieces_;

    void redraw();
    QColor squareColor(chess::Square square) const;
    QString pieceResource(const RenderPiece& piece) const;
    static bool contains(const std::vector<chess::Square>& squares, chess::Square square);
};

#endif // CHESS_BOARD_SCENE_H
