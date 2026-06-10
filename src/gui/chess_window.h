#ifndef CHESS_WINDOW_H
#define CHESS_WINDOW_H

#include "chess/game.h"

#include <QMainWindow>

#include <optional>

class QAction;
class ChessBoardScene;
class QCloseEvent;

class ChessWindow final : public QMainWindow {
    Q_OBJECT

  public:
    explicit ChessWindow(QWidget* parent = nullptr);

  protected:
    void closeEvent(QCloseEvent* event) override;

  private:
    chess::Game game_;
    ChessBoardScene* boardScene_ = nullptr;
    std::optional<chess::Square> selected_;

    QAction* showMovesAction_ = nullptr;
    QAction* showEnemyThreatsAction_ = nullptr;
    QAction* showFriendlyThreatsAction_ = nullptr;
    QAction* newGameAction_ = nullptr;
    QAction* openAction_ = nullptr;
    QAction* saveAction_ = nullptr;
    QAction* undoAction_ = nullptr;
    QAction* redoAction_ = nullptr;
    QAction* exitAction_ = nullptr;

    void createActions();
    void createMenus();
    void refresh();
    void handleSquareClick(chess::Square square);
    void startNewGame();
    void saveGame();
    void loadGame();
    void undo();
    void redo();
};

#endif // CHESS_WINDOW_H
