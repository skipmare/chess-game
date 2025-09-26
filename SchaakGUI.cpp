//
// Created by toonc on 12/17/2021.
//

#include "SchaakGUI.h"
#include "guicode/message.h"
#include "guicode/fileIO.h"
#include "iostream"

// Constructor
SchaakGUI::SchaakGUI():ChessWindow(nullptr) {
    g.setStartBord();
    update();
}

// Update de inhoud van de grafische weergave van het schaakbord (scene)
// en maak het consistent met de game state in variabele g.
void SchaakGUI::update() {
    clearBoard();
    removeAllPieceThreats();
    for (int row = 0; row < 8; ++row) {
        for (int kol = 0; kol < 8; ++kol) {
            if (SchaakStuk *piece = g.getPiece(row, kol)) {
                setItem(row, kol, piece);
                if (displayKills() && selectedPiece == nullptr) {
                    std::vector<std::pair<int, int>> threats = g.Threatened_Enemy(g.getTurn());
                    for (const auto &threat: threats) {
                        setPieceThreat(threat.first, threat.second, true);
                    }
                }
                if (displayKills() == false) {
                    std::vector<std::pair<int, int>> threats = g.Threatened_Enemy(g.getTurn());
                    for (const auto &threat: threats) {
                        setPieceThreat(threat.first, threat.second, false);
                    }

                }if(displayThreats() && selectedPiece == nullptr){
                    std::vector<std::pair<int, int>> threats = g.Threatening_Friendly(g.getTurn());
                    for (const auto &threat: threats) {
                        setPieceThreat(threat.first, threat.second, true);
                    }
                }if(displayThreats() == false){
                    std::vector<std::pair<int, int>> threats = g.Threatening_Friendly(g.getTurn());
                    for (const auto &threat: threats) {
                        setPieceThreat(threat.first, threat.second, false);
                    }
                }
            }
        }
    }
}


// Deze functie wordt opgeroepen telkens er op het schaakbord
// geklikt wordt. x,y geeft de positie aan waar er geklikt
// werd; r is de 0-based rij, k de 0-based kolom
void SchaakGUI::clicked(int r, int k) {
    static SchaakStuk* selectedPiece = nullptr;
    bool isWhiteTurn = g.getTurn();
    update();

    if (selectedPiece == nullptr) {
        SchaakStuk* clickedPiece = g.getPiece(r, k);
        update();

        if (clickedPiece != nullptr && clickedPiece->getKleur() == (isWhiteTurn ? wit : zwart)){
            selectedPiece = clickedPiece;
            update();

            std::vector<std::pair<int, int>> validMoves = selectedPiece->geldige_zetten(g);
            setTileSelect(selectedPiece->getPositie(g).first, selectedPiece->getPositie(g).second, true);
            std::vector<std::pair<int,int>> test_getValidMoves = g.getValidMoves(selectedPiece);
            std::vector<std::pair<int,int>> test_getThreats = g.getThreatpairs(selectedPiece);
            if(displayMoves()){
                for (const auto& move : test_getValidMoves) {
                    setTileFocus(move.first, move.second, true);
                }
                for(const auto& threat : test_getThreats) {
                    setTileThreat(threat.first, threat.second, true);
                }
            }
        }
    } else {
        setTileSelect(selectedPiece->getPositie(g).first, selectedPiece->getPositie(g).second, false);
        std::vector<std::pair<int, int>> validMoves = selectedPiece->geldige_zetten(g);
        std::vector<std::pair<int,int>> test_getValidMoves = g.getValidMoves(selectedPiece);
        std::vector<std::pair<int,int>> test_getThreats = g.getThreatpairs(selectedPiece);

        for (const auto& move : test_getValidMoves) {
            setTileFocus(move.first, move.second, false);
        }
        for (const auto& threat : test_getThreats) {
            setTileThreat(threat.first, threat.second, false);
        }

        if (selectedPiece->getPositie(g) == std::make_pair(r, k)) {
            selectedPiece = nullptr;
            update();
        }
        else {
            if (std::find(test_getValidMoves.begin(), test_getValidMoves.end(), std::make_pair(r, k)) != test_getValidMoves.end()) {
                g.LogGameBoard();
                bool moveSuccessful = g.move(selectedPiece, r, k);
                if (moveSuccessful) {
                    update();
                    isWhiteTurn = !isWhiteTurn;
                    g.setTurn(isWhiteTurn);
                    update();
                    std::string gameStatusMessage = g.gameStatus();
                    if (gameStatusMessage != "The game is ongoing.") {
                        message(gameStatusMessage.c_str());
                    }if(g.GameOver()){
                        message("Restart Game?");
                        newGame();
                        g.setGameOver(false);
                        std::cout<<g.GameOver()<<std::endl;
                    }
                }
                selectedPiece = nullptr;
                update();
            } else {
                message("Deze zet is ongeldig(out of range, of schaak!).");
                selectedPiece = nullptr;
                update();
            }
        }
    }
}




void SchaakGUI::newGame()
{
    g.NewGame();
    g.setTurn(true);
    update();
}


void SchaakGUI::save() {
    QFile file;
    if (openFileToWrite(file)) {
        QDataStream out(&file);
        // Save the current turn
        out << (g.getTurn() ? QString("w") : QString("b"));
        for (int r=0;r<8;r++) {
            for (int k=0;k<8;k++) {
                SchaakStuk* piece = g.getPiece(r,k);
                if (piece) {
                    out << QString::fromStdString(piece->GetName());
                } else {
                    out << QString("..");
                }
            }
        }
    }
}

void SchaakGUI::open() {
    QFile file;
    if (openFileToRead(file)) {
        try {
            QDataStream in(&file);
            QString turn;
            in >> turn;
            g.setTurn(turn == "w" ? true : false);
            QString debugstring;
            for (int r=0;r<8;r++) {
                for (int k=0;k<8;k++) {
                    QString piece;
                    in >> piece;
                    debugstring += piece + " ";
                    if (in.status()!=QDataStream::Ok) {
                        throw QString("Ongeldig formaat");
                    }
                }
            }
            g.ClearBoardGame();
            g.debugstringToBoard(debugstring.toStdString());
        } catch (QString& Q) {
            message(Q);
        }
    }
    g.clearStacks();
    update();
}

void SchaakGUI::undo() {
    bool after_undo_isWhiteTurn = g.getTurn();
    g.undo();
    if(g.getperformedUndo()){
        g.setTurn(!after_undo_isWhiteTurn);
    }
    update();
}

void SchaakGUI::redo() {
    bool before_redo_isWhiteTurn = g.getTurn();
    g.redo();
    if(g.getperformedRedo()){
        g.setTurn(!before_redo_isWhiteTurn);
    }
    update();
}


void SchaakGUI::visualizationChange() {
    QString visstring = QString(displayMoves()?"T":"F")+(displayKills()?"T":"F")+(displayThreats()?"T":"F");
    message(QString("Nieuwe settings : ")+visstring);
    update();
}










