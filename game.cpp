
#include<iostream>
#include "game.h"
#include <sstream>

Game::Game() {}

Game::~Game() {}

// Zet het bord klaar; voeg de stukken op de jusite plaats toe
void Game::setStartBord() {
    for (int i = 0; i < 8; i++) {
        Pion* Zpion = new Pion(zwart);
        schaakbord[1][i] = Zpion;
        allPieces.push_back(Zpion);

        Pion* Wpion = new Pion(wit);
        schaakbord[6][i] = Wpion;
        allPieces.push_back(Wpion);
    }

    Toren* Ztoren1 = new Toren(zwart);
    schaakbord[0][0] = Ztoren1;
    allPieces.push_back(Ztoren1);
    Toren* Ztoren2 = new Toren(zwart);
    schaakbord[0][7] = Ztoren2;
    allPieces.push_back(Ztoren2);
    Toren* Wtoren1 = new Toren(wit);
    schaakbord[7][0] = Wtoren1;
    allPieces.push_back(Wtoren1);
    Toren* Wtoren2 = new Toren(wit);
    schaakbord[7][7] = Wtoren2;
    allPieces.push_back(Wtoren2);

    Paard* Zpaard1 = new Paard(zwart);
    schaakbord[0][1] = Zpaard1;
    allPieces.push_back(Zpaard1);
    Paard* Zpaard2 = new Paard(zwart);
    schaakbord[0][6] = Zpaard2;
    allPieces.push_back(Zpaard2);
    Paard* Wpaard1 = new Paard(wit);
    schaakbord[7][1] = Wpaard1;
    allPieces.push_back(Wpaard1);
    Paard* Wpaard2 = new Paard(wit);
    schaakbord[7][6] = Wpaard2;
    allPieces.push_back(Wpaard2);

    Loper* Zloper1 = new Loper(zwart);
    schaakbord[0][2] = Zloper1;
    allPieces.push_back(Zloper1);
    Loper* Zloper2 = new Loper(zwart);
    schaakbord[0][5] = Zloper2;
    allPieces.push_back(Zloper2);
    Loper* Wloper1 = new Loper(wit);
    schaakbord[7][2] = Wloper1;
    allPieces.push_back(Wloper1);
    Loper* Wloper2 = new Loper(wit);
    schaakbord[7][5] = Wloper2;
    allPieces.push_back(Wloper2);

    Koning* Zkoning = new Koning(zwart);
    schaakbord[0][4] = Zkoning;
    allPieces.push_back(Zkoning);
    Koning* Wkoning = new Koning(wit);
    schaakbord[7][4] = Wkoning;
    allPieces.push_back(Wkoning);

    Koningin* Zkoningin = new Koningin(zwart);
    schaakbord[0][3] = Zkoningin;
    allPieces.push_back(Zkoningin);
    Koningin* Wkoningin = new Koningin(wit);
    schaakbord[7][3] = Wkoningin;
    allPieces.push_back(Wkoningin);
}

// Verplaats stuk s naar positie (r,k)
// Als deze move niet mogelijk is, wordt false teruggegeven
// en verandert er niets aan het schaakbord.
// Anders wordt de move uitgevoerd en wordt true teruggegeven
bool Game::move(SchaakStuk* s, int r, int k) {
    std::vector<std::pair<int,int>> v = s->geldige_zetten(*this);
    SchaakStuk* Temp = s;
    int TempR = getPieceRow(s);
    int TempK = getPieceCol(s);

    for (int i = 0; i < v.size(); i++) {
        if (v[i].first == r && v[i].second == k) {
            schaakbord[getPieceRow(s)][getPieceCol(s)] = nullptr;
            schaakbord[r][k] = s;
            if(this->schaak(s->getKleur())){
                schaakbord[TempR][TempK] = Temp;
                schaakbord[r][k] = nullptr;
                return false;
            }

            return true;
        }
    }
        return false;

}

// Geeft true als kleur schaak staat
bool Game::schaak(zw kleur) {
    SchaakStuk* King;
    std::vector<SchaakStuk*> pieces_of_opposite_color;

    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(schaakbord[i][j] != nullptr) {
                if(schaakbord[i][j]->getKleur() == kleur) {
                    if(schaakbord[i][j]->piece().type() == Piece::King) {
                        King = schaakbord[i][j];
                    }
                }else{
                    pieces_of_opposite_color.push_back(schaakbord[i][j]);
                }
            }
        }
    }

    for(int i = 0; i < pieces_of_opposite_color.size(); i++) {
        std::vector<std::pair<int,int>> v = pieces_of_opposite_color[i]->geldige_zetten(*this);
        for(int j = 0; j < v.size(); j++) {
            if(v[j].first == getPieceRow(King) && v[j].second == getPieceCol(King)) {
                return true;
            }
        }
    }

    return false;
}

// Geeft true als kleur schaakmat staat
bool Game::schaakmat(zw kleur) {
    if(!schaak(kleur)){
        return false;
    }


    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == kleur) {

                std::vector<std::pair<int,int>> moves = schaakbord[i][j]->geldige_zetten(*this);
                for(const auto& move : moves) {

                    SchaakStuk* temp = schaakbord[move.first][move.second];
                    schaakbord[move.first][move.second] = schaakbord[i][j];
                    schaakbord[i][j] = nullptr;
                    bool stillInCheck = schaak(kleur);
                    schaakbord[i][j] = schaakbord[move.first][move.second];
                    schaakbord[move.first][move.second] = temp;

                    if(!stillInCheck) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
    while(true){

    }
}

// Geeft true als kleur pat staat
// (pat = geen geldige zet mogelijk, maar kleur staat niet schaak;
// dit resulteert in een gelijkspel)
bool Game::pat(zw kleur) {
    if(schaak(kleur)){
        return false;
    }

    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == kleur) {

                std::vector<std::pair<int,int>> moves = schaakbord[i][j]->geldige_zetten(*this);
                for(const auto& move : moves) {
                    bool moveSuccessful = false;
                    SchaakStuk* temp = schaakbord[i][j];
                    SchaakStuk* tempDest = schaakbord[move.first][move.second];
                    int tempR = i;
                    int tempK = j;
                    if(this->move(schaakbord[i][j], move.first, move.second)){
                        moveSuccessful = true; // Remove bool
                    }

                    schaakbord[tempR][tempK] = temp;
                    schaakbord[move.first][move.second] = tempDest;

                    if(moveSuccessful) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// Geeft een pointer naar het schaakstuk dat op rij r, kolom k staat
// Als er geen schaakstuk staat op deze positie, geef nullptr terug
SchaakStuk* Game::getPiece(int r, int k) {
    if(schaakbord[r][k] != nullptr) {
        return schaakbord[r][k];
    }else{
        return nullptr;
    };
}

// Zet het schaakstuk waar s naar verwijst neer op rij r, kolom k.
// Als er al een schaakstuk staat, wordt het overschreven.
// Bewaar in jouw datastructuur de *pointer* naar het schaakstuk,
// niet het schaakstuk zelf.
void Game::setPiece(int r, int k, SchaakStuk* s) {
    if (schaakbord[r][k] != nullptr) {
        delete schaakbord[r][k];
    }
    schaakbord[r][k] = s;
}

// Geeft de rij terug waar schaakstuk s staat
int Game::getPieceRow(SchaakStuk* s) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (schaakbord[i][j] == s) {
                return i;
            }
        }
    }
    return -1;
}

// Geeft de kolom terug waar schaakstuk s staat
int Game::getPieceCol(SchaakStuk* s) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (schaakbord[i][j] == s) {
                return j;
            }
        }
    }
    return -1;
}

std::string Game::gameStatus() {
    if(schaakmat(wit)){
        setGameOver(true);
        return "Wit is schaakmat!";
    } else if(schaakmat(zwart)){
        setGameOver(true);
        return "Zwart is schaakmat!";
    } else if(pat(wit)){
        setGameOver(true);
        return "Wit is pat!";
    } else if(pat(zwart)){
        setGameOver(true);
        return "Zwart is pat!";
    } else if(schaak(wit)){
        return "Wit is schaak!";
    } else if(schaak(zwart)){
        return "Zwart is schaak!";
    } else {
        return "The game is ongoing.";
    }
}

std::vector<std::pair<int, int>> Game::getValidMoves(SchaakStuk* selectedPiece) {
    std::vector<std::pair<int,int>> v = selectedPiece->geldige_zetten(*this);
    std::vector<std::pair<int,int>> filtered_actualMoves;
    SchaakStuk* Temp = selectedPiece;
    int TempR = getPieceRow(selectedPiece);
    int TempK = getPieceCol(selectedPiece);

    for (int i = 0; i < v.size(); i++) {
        int r = v[i].first;
        int k = v[i].second;

        SchaakStuk* s = schaakbord[TempR][TempK];
        schaakbord[TempR][TempK] = nullptr;
        SchaakStuk* targetPiece = schaakbord[r][k];
        schaakbord[r][k] = s;

        if(!this->schaak(selectedPiece->getKleur())) {
            filtered_actualMoves.push_back(v[i]);
        }

        schaakbord[TempR][TempK] = s;
        schaakbord[r][k] = targetPiece;
    }

    return filtered_actualMoves;
}

std::vector<std::pair<int,int>> Game::getValidThreatMoves(SchaakStuk* selectedPiece) {
    std::vector<std::pair<int,int>> v = selectedPiece->geldige_zetten_threat(*this);
    std::vector<std::pair<int,int>> filtered_actualMoves;
    int TempR = getPieceRow(selectedPiece);
    int TempK = getPieceCol(selectedPiece);
    if(selectedPiece->piece().type() == Piece::King){
        for (int i = 0; i < v.size(); i++) {
            int r = v[i].first;
            int k = v[i].second;

            SchaakStuk* s = schaakbord[TempR][TempK];
            schaakbord[TempR][TempK] = nullptr;
            SchaakStuk* targetPiece = schaakbord[r][k];
            schaakbord[r][k] = s;

        if(!this->schaakmat(selectedPiece->getKleur())){
                filtered_actualMoves.push_back(v[i]);
            }

            schaakbord[TempR][TempK] = s;
            schaakbord[r][k] = targetPiece;
        }
    }

    for (int i = 0; i < v.size(); i++) {
        int r = v[i].first;
        int k = v[i].second;

        SchaakStuk* s = schaakbord[TempR][TempK];
        schaakbord[TempR][TempK] = nullptr;
        SchaakStuk* targetPiece = schaakbord[r][k];
        schaakbord[r][k] = s;

        if(!this->schaak(selectedPiece->getKleur())){
            filtered_actualMoves.push_back(v[i]);
           }

        schaakbord[TempR][TempK] = s;
        schaakbord[r][k] = targetPiece;
    }

    return filtered_actualMoves;
}

std::vector<std::pair<int,int>> Game::getThreatpairs(SchaakStuk* selectedPiece) {
        std::vector<std::pair<int, int>> v = getValidMoves(selectedPiece);
        std::vector<std::pair<int, int>> threatPairs;
        std::vector<std::pair<int,int>> All_Pawn_Threats;


        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                SchaakStuk *otherPiece = schaakbord[i][j];
                if (otherPiece != nullptr && otherPiece->getKleur() != selectedPiece->getKleur()) {
                    if (otherPiece->piece().type() == Piece::Pawn) {
                        std::vector<std::pair<int, int>> pawnThreats = getThreatpairs_pawns(otherPiece);
                        for (const auto &threat : pawnThreats) {
                            All_Pawn_Threats.push_back(threat);
                        }

                    } else {
                        std::vector<std::pair<int, int>> otherPieceMoves = getValidThreatMoves(otherPiece);
                        for (const auto &move: otherPieceMoves) {
                            if (std::find(v.begin(), v.end(), move) != v.end()) {
                                threatPairs.push_back(move);
                            }
                        }
                    }
                    for(const auto& threat : All_Pawn_Threats){
                        if(std::find(v.begin(), v.end(), threat) != v.end()){
                            threatPairs.push_back(threat);
                        }
                    }
                }
            }

        }
        return threatPairs;

    }

std::vector<std::pair<int,int>> Game::getThreatpairs_pawns(SchaakStuk* selectedPiece) {
    int Current_r = getPieceRow(selectedPiece);
    int Current_k = getPieceCol(selectedPiece);
    std::vector<std::pair<int,int>> All_Pawn_Threats;

    if(selectedPiece->getKleur() == zwart){
        if(Current_r + 1 < 8 && Current_k + 1 < 8){
            All_Pawn_Threats.push_back(std::make_pair(Current_r + 1, Current_k + 1));
        }
        if(Current_r + 1 < 8 && Current_k - 1 >= 0){
            All_Pawn_Threats.push_back(std::make_pair(Current_r + 1, Current_k - 1));
        }
    }else{
        if(Current_r - 1 >= 0 && Current_k + 1 < 8){
            All_Pawn_Threats.push_back(std::make_pair(Current_r - 1, Current_k + 1));
        }
        if(Current_r - 1 >= 0 && Current_k - 1 >= 0){
            All_Pawn_Threats.push_back(std::make_pair(Current_r - 1, Current_k - 1));
        }
    }
        return All_Pawn_Threats;
    }

std::vector<std::pair<int,int>> Game::Threatened_Enemy(bool isWhite) {
    std::vector<std::pair<int,int>> Threatened;
    std::vector<std::pair<int,int>> all_Schaakstuks_own_moves;
    std::vector<std::pair<int,int>> all_Schaakstuks_enemy_pos;
    if (isWhite) {
        for(int i = 0; i < 8; i++) {
            for(int j = 0; j < 8; j++) {
                if(schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == wit) {
                    std::vector<std::pair<int,int>> moves = getValidMoves(schaakbord[i][j]);
                    for(const auto& move : moves) {
                        all_Schaakstuks_own_moves.push_back(move);
                    }
                }if(schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == zwart){
                    all_Schaakstuks_enemy_pos.push_back(std::make_pair(i,j));
                }
            }
        }for(const auto& pos : all_Schaakstuks_enemy_pos){
            if(std::find(all_Schaakstuks_own_moves.begin(), all_Schaakstuks_own_moves.end(), pos) != all_Schaakstuks_own_moves.end()){
                Threatened.push_back(pos);
            }
        }


    }else{
        for(int i = 0; i < 8; i++) {
            for(int j = 0; j < 8; j++) {
                if(schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == zwart) {
                    std::vector<std::pair<int,int>> moves = getValidMoves(schaakbord[i][j]);
                    for(const auto& move : moves) {
                        all_Schaakstuks_own_moves.push_back(move);
                    }
                }if(schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == wit){
                    all_Schaakstuks_enemy_pos.push_back(std::make_pair(i,j));
                }
            }
        }for(const auto& pos : all_Schaakstuks_enemy_pos){
            if(std::find(all_Schaakstuks_own_moves.begin(), all_Schaakstuks_own_moves.end(), pos) != all_Schaakstuks_own_moves.end()){
                Threatened.push_back(pos);
            }
        }
    }
    return Threatened;
}

std::vector<std::pair<int,int>> Game::Threatening_Friendly(bool isWhite) {
    std::vector<std::pair<int, int>> Friendly_moves_that_threaten;
    std::vector<std::pair<std::pair<int,int>,SchaakStuk*>> all_Schaakstuks_own_moves;
    std::vector<std::pair<int,int>> all_Schaakstuks_enemy_pos;

    for(int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (isWhite) {
                if (schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == wit) {
                    std::vector<std::pair<int, int>> moves = getValidMoves(schaakbord[i][j]);
                    for (const auto &move: moves) {
                        all_Schaakstuks_own_moves.push_back(std::make_pair(move, schaakbord[i][j]));
                    }
                }
                if (schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == zwart) {
                    all_Schaakstuks_enemy_pos.push_back(std::make_pair(i, j));
                }
            } else {
                if (schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == zwart) {
                    std::vector<std::pair<int, int>> moves = getValidMoves(schaakbord[i][j]);
                    for (const auto &move: moves) {
                        all_Schaakstuks_own_moves.push_back(std::make_pair(move, schaakbord[i][j]));
                    }
                }
                if (schaakbord[i][j] != nullptr && schaakbord[i][j]->getKleur() == wit) {
                    all_Schaakstuks_enemy_pos.push_back(std::make_pair(i, j));
                }

            }
        }
    } for(const auto& pos : all_Schaakstuks_enemy_pos){
        for(const auto& move : all_Schaakstuks_own_moves){
            if(move.first == pos){
                int r = getPieceRow(move.second);
                int k = getPieceCol(move.second);
                Friendly_moves_that_threaten.push_back(std::make_pair(r,k));
            }
        }
    }

    return Friendly_moves_that_threaten;
}


void Game::setTurn(bool isWhite) {
    this->isWhiteTurn = isWhite;
}

bool Game::getTurn() {
    return this->isWhiteTurn;
}

void Game::setSelected(bool selected) {
    this->selected = selected;
}

bool Game::Selected(){
    return this->selected;
}

void Game::NewGame(){
    for(SchaakStuk* piece : allPieces) {
        delete piece;
    }
    allPieces.clear();

    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            schaakbord[i][j] = nullptr;
        }
    }

    this->isWhiteTurn = true;
    setStartBord();
}

void Game::LogGameBoard() {

    while(!redoStack.empty()) {
        SchaakStuk*** temp = redoStack.top();
        redoStack.pop();
        for(int i = 0; i < 8; i++) {
            delete[] temp[i];
        }
        delete[] temp;
    }

    SchaakStuk*** copy = new SchaakStuk**[8];

    for(int i = 0; i < 8; i++) {
        copy[i] = new SchaakStuk*[8];
        for(int j = 0; j < 8; j++) {
            copy[i][j] = schaakbord[i][j];
        }
    }

    this->undoStack.push(copy);
}

void Game::undo(){
    if(undoStack.empty()){
        std::cout<<"You cannot undo your oppnent's move"<<std::endl;
        this->setperformedUndo(false);
        return;
    }

    SchaakStuk*** Current = new SchaakStuk**[8];
for(int i = 0; i < 8; i++) {
        Current[i] = new SchaakStuk*[8];
        for(int j = 0; j < 8; j++) {
            Current[i][j] = schaakbord[i][j];
        }
    }

    SchaakStuk*** temp = undoStack.top();
    undoStack.pop();

    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            schaakbord[i][j] = temp[i][j];
        }
    }


    while(!redoStack.empty()) {
        SchaakStuk*** temp = redoStack.top();
        redoStack.pop();
        for(int i = 0; i < 8; i++) {
            delete[] temp[i];
        }
        delete[] temp;
    }

    while(!undoStack.empty()){
        SchaakStuk*** temp = undoStack.top();
        undoStack.pop();
        for(int i = 0; i < 8; i++) {
            delete[] temp[i];
        }
        delete[] temp;
    }
    redoStack.push(Current);
    this->setperformedUndo(true);
}

void Game::redo(){
    if(redoStack.empty()){
        std::cout<<"You cannot redo your oppnent's move"<<std::endl;
        this->performedRedo = false;
        return;
    }
    SchaakStuk*** Current = new SchaakStuk**[8];
    for(int i = 0; i < 8; i++) {
        Current[i] = new SchaakStuk*[8];
        for(int j = 0; j < 8; j++) {
            Current[i][j] = schaakbord[i][j];
        }
    }

    SchaakStuk*** temp = redoStack.top();
    redoStack.pop();

    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            schaakbord[i][j] = temp[i][j];
        }
    }
this->performedRedo = true;
    undoStack.push(Current);
}

void Game::setperformedUndo(bool performedUndo) {
    this->performedUndo = performedUndo;
}

bool Game::getperformedUndo() {
    return this->performedUndo;
}

bool Game::getperformedRedo() {
    return this->performedRedo;
}

void Game::ClearBoardGame(){
    for(int i = 0; i < 8; i++){
        for(int j = 0; j < 8; j++){
            schaakbord[i][j] = nullptr;
        }
    }
}

void Game::debugstringToBoard(std::string debugstring) {
    std::vector<SchaakStuk *> copy = allPieces;
    std::string dstring = debugstring;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            std::string piece;
            if (!dstring.empty()) {
                piece = dstring.substr(0, 2); // get the first two characters
                dstring = dstring.substr(3); // remove the processed piece and the space
            }
            this->setPiece(i, j, getPiece_from_string(piece));
        }
    }
    allPieces = copy;
}

SchaakStuk* Game::getPiece_from_string(std::string piece) {

        if (piece[0] == 'P') {
            if (piece[1] == 'b') {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Pawn && s->getKleur() == zwart) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }
            } else {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Pawn && s->getKleur() == wit) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }
            }
        } else if (piece[0] == 'R') {
            if (piece[1] == 'b') {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Rook && s->getKleur() == zwart) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            } else {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Rook && s->getKleur() == wit) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            }
        } else if (piece[0] == 'N') {
            if (piece[1] == 'b') {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Knight && s->getKleur() == zwart) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            } else {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Knight && s->getKleur() == wit) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            }
        } else if (piece[0] == 'B') {
            if (piece[1] == 'b') {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Bishop && s->getKleur() == zwart) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            } else {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Bishop && s->getKleur() == wit) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            }
        } else if (piece[0] == 'Q') {
            if (piece[1] == 'b') {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Queen && s->getKleur() == zwart) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            } else {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::Queen && s->getKleur() == wit) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            }
        } else if (piece[0] == 'K') {
            if (piece[1] == 'b') {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::King && s->getKleur() == zwart) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }
            } else {
                for (SchaakStuk *s: allPieces) {
                    if (s->piece().type() == Piece::King && s->getKleur() == wit) {
                        allPieces.erase(std::remove(allPieces.begin(), allPieces.end(), s), allPieces.end());
                        return s;
                    }
                }

            }
        } else if (piece == "..") {
            return nullptr;
        }

    }

void Game::clearStacks() {
        while(!undoStack.empty()) {
            SchaakStuk*** temp = undoStack.top();
            undoStack.pop();
            for(int i = 0; i < 8; i++) {
                delete[] temp[i];
            }
            delete[] temp;
        }

        while(!redoStack.empty()) {
            SchaakStuk*** temp = redoStack.top();
            redoStack.pop();
            for(int i = 0; i < 8; i++) {
                delete[] temp[i];
            }
            delete[] temp;
        }
    }

void Game::setGameOver(bool gameover) {
    this->gameover = gameover;
}

bool Game::GameOver() {
    return this->gameover;
}

