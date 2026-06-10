#include "chess_window.h"

#include "chess_board_scene.h"
#include "dialogs.h"

#include <QAction>
#include <QCloseEvent>
#include <QGraphicsView>
#include <QKeySequence>
#include <QMenuBar>
#include <QMessageBox>

#include <stdexcept>

ChessWindow::ChessWindow(QWidget* parent) : QMainWindow(parent), boardScene_(new ChessBoardScene(this)) {
    auto* view = new QGraphicsView(boardScene_, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setRenderHint(QPainter::SmoothPixmapTransform);
    setCentralWidget(view);
    setWindowTitle("Chess");
    setFixedSize(470, 520);

    connect(boardScene_, &ChessBoardScene::squareClicked, this, &ChessWindow::handleSquareClick);
    createActions();
    createMenus();
    refresh();
}

void ChessWindow::createActions() {
    newGameAction_ = new QAction("&New game", this);
    newGameAction_->setShortcut(QKeySequence::New);
    connect(newGameAction_, &QAction::triggered, this, &ChessWindow::startNewGame);

    openAction_ = new QAction("&Open", this);
    openAction_->setShortcut(QKeySequence::Open);
    connect(openAction_, &QAction::triggered, this, &ChessWindow::loadGame);

    saveAction_ = new QAction("&Save", this);
    saveAction_->setShortcut(QKeySequence::Save);
    connect(saveAction_, &QAction::triggered, this, &ChessWindow::saveGame);

    undoAction_ = new QAction("&Undo", this);
    undoAction_->setShortcut(QKeySequence::Undo);
    connect(undoAction_, &QAction::triggered, this, &ChessWindow::undo);

    redoAction_ = new QAction("&Redo", this);
    redoAction_->setShortcut(QKeySequence::Redo);
    connect(redoAction_, &QAction::triggered, this, &ChessWindow::redo);

    exitAction_ = new QAction("E&xit", this);
    exitAction_->setShortcut(QKeySequence::Quit);
    connect(exitAction_, &QAction::triggered, this, &QWidget::close);

    showMovesAction_ = new QAction("Show &valid moves", this);
    showMovesAction_->setCheckable(true);
    showMovesAction_->setChecked(true);
    connect(showMovesAction_, &QAction::triggered, this, &ChessWindow::refresh);

    showEnemyThreatsAction_ = new QAction("Show threatened &enemy pieces", this);
    showEnemyThreatsAction_->setCheckable(true);
    showEnemyThreatsAction_->setChecked(true);
    connect(showEnemyThreatsAction_, &QAction::triggered, this, &ChessWindow::refresh);

    showFriendlyThreatsAction_ = new QAction("Show threatened &friendly pieces", this);
    showFriendlyThreatsAction_->setCheckable(true);
    showFriendlyThreatsAction_->setChecked(true);
    connect(showFriendlyThreatsAction_, &QAction::triggered, this, &ChessWindow::refresh);
}

void ChessWindow::createMenus() {
    QMenu* fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction(newGameAction_);
    fileMenu->addAction(openAction_);
    fileMenu->addAction(saveAction_);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction_);

    QMenu* gameMenu = menuBar()->addMenu("&Game");
    gameMenu->addAction(undoAction_);
    gameMenu->addAction(redoAction_);

    QMenu* viewMenu = menuBar()->addMenu("&View");
    viewMenu->addAction(showMovesAction_);
    viewMenu->addAction(showEnemyThreatsAction_);
    viewMenu->addAction(showFriendlyThreatsAction_);
}

void ChessWindow::refresh() {
    std::vector<chess::Square> legalMoves;
    std::vector<chess::Square> threatenedMoves;
    std::vector<chess::Square> threatenedPieces;

    if (selected_ && showMovesAction_->isChecked()) {
        legalMoves = game_.legalMoves(*selected_);
        threatenedMoves = game_.threatenedMoves(*selected_);
    } else if (!selected_) {
        if (showEnemyThreatsAction_->isChecked()) {
            threatenedPieces = game_.threatenedEnemyPieces(game_.turn());
        }
        if (showFriendlyThreatsAction_->isChecked()) {
            const auto friendly = game_.threatenedFriendlyPieces(game_.turn());
            threatenedPieces.insert(threatenedPieces.end(), friendly.begin(), friendly.end());
        }
    }
    boardScene_->render(game_, selected_, legalMoves, threatenedMoves, threatenedPieces);
}

void ChessWindow::handleSquareClick(chess::Square square) {
    if (game_.isGameOver()) {
        dialogs::showMessage(this, "The game is over. Start a new game to continue.");
        return;
    }

    if (!selected_) {
        const chess::Piece* piece = game_.pieceAt(square);
        if (piece != nullptr && piece->color() == game_.turn()) {
            selected_ = square;
            refresh();
        }
        return;
    }

    if (*selected_ == square) {
        selected_.reset();
        refresh();
        return;
    }

    if (!game_.makeMove(*selected_, square)) {
        dialogs::showMessage(this, "That move is invalid or would leave your king in check.");
        selected_.reset();
        refresh();
        return;
    }

    selected_.reset();
    const chess::PositionState state = game_.positionState();
    refresh();
    if (state != chess::PositionState::Ongoing) {
        dialogs::showMessage(this, game_.statusMessage());
    }
}

void ChessWindow::startNewGame() {
    game_.reset();
    selected_.reset();
    refresh();
}

void ChessWindow::saveGame() { dialogs::saveGame(this, game_.serialize()); }

void ChessWindow::loadGame() {
    const auto serialized = dialogs::loadGame(this);
    if (!serialized) {
        return;
    }
    try {
        game_.load(*serialized);
        selected_.reset();
        refresh();
    } catch (const std::exception& error) {
        dialogs::showMessage(this, error.what());
    }
}

void ChessWindow::undo() {
    selected_.reset();
    game_.undo();
    refresh();
}

void ChessWindow::redo() {
    selected_.reset();
    game_.redo();
    refresh();
}

void ChessWindow::closeEvent(QCloseEvent* event) {
    const auto answer =
        QMessageBox::question(this, "Exit game", "Exit the game?\nUnsaved changes will be lost.");
    answer == QMessageBox::Yes ? event->accept() : event->ignore();
}
