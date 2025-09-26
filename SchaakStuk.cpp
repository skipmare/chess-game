

#include "SchaakStuk.h"
#include "game.h"
#include <iostream>

std::vector<std::pair<int,int>> Pion::geldige_zetten(Game& g) {
    std::vector<std::pair<int, int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    if (this->getKleur() == wit) {
        if (r == 6) {
            if (g.getPiece(r - 1, k) == nullptr) {
                v_moves.push_back(std::make_pair(r - 1, k));
                if (g.getPiece(r - 2, k) == nullptr) {
                    v_moves.push_back(std::make_pair(r - 2, k));
                }
            }
            if (g.getPiece(r - 1, k - 1) != nullptr && g.getPiece(r - 1, k - 1)->getKleur() == zwart) {
                v_moves.push_back(std::make_pair(r - 1, k - 1));
            }
            if (g.getPiece(r - 1, k + 1) != nullptr && g.getPiece(r - 1, k + 1)->getKleur() == zwart) {
                v_moves.push_back(std::make_pair(r - 1, k + 1));
            }
        } else {
            if (g.getPiece(r - 1, k) == nullptr) {
                v_moves.push_back(std::make_pair(r - 1, k));
            }
            if (g.getPiece(r - 1, k - 1) != nullptr && g.getPiece(r - 1, k - 1)->getKleur() == zwart) {
                v_moves.push_back(std::make_pair(r - 1, k - 1));
            }
            if (g.getPiece(r - 1, k + 1) != nullptr && g.getPiece(r - 1, k + 1)->getKleur() == zwart) {
                v_moves.push_back(std::make_pair(r - 1, k + 1));
            }
        }
    } else {
        if (r == 1) {
            if (g.getPiece(r + 1, k) == nullptr) {
                v_moves.push_back(std::make_pair(r + 1, k));
                if (g.getPiece(r + 2, k) == nullptr) {
                    v_moves.push_back(std::make_pair(r + 2, k));
                }
            }
            if (g.getPiece(r + 1, k - 1) != nullptr && g.getPiece(r + 1, k - 1)->getKleur() == wit) {
                v_moves.push_back(std::make_pair(r + 1, k - 1));
            }
            if (g.getPiece(r + 1, k + 1) != nullptr && g.getPiece(r + 1, k + 1)->getKleur() == wit) {
                v_moves.push_back(std::make_pair(r + 1, k + 1));
            }
        } else {
            if (g.getPiece(r + 1, k) == nullptr) {
                v_moves.push_back(std::make_pair(r + 1, k));
            }
            if (g.getPiece(r + 1, k - 1) != nullptr && g.getPiece(r + 1, k - 1)->getKleur() == wit) {
                v_moves.push_back(std::make_pair(r + 1, k - 1));
            }
            if (g.getPiece(r + 1, k + 1) != nullptr && g.getPiece(r + 1, k + 1)->getKleur() == wit) {
                v_moves.push_back(std::make_pair(r + 1, k + 1));
            }
        }
    }
    return v_moves;
}

std::vector<std::pair<int,int>> Pion::geldige_zetten_threat(Game &g) {
std::vector<std::pair<int, int>> v_moves;
    return v_moves;
}

std::vector<std::pair<int,int>> Toren::geldige_zetten(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    for (int i = r - 1; i >= 0; --i) {
        if (g.getPiece(i, k) == nullptr) {
            v_moves.push_back(std::make_pair(i, k));
        } else {
            if (g.getPiece(i, k)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(i, k));
            }
            break;
        }
    }

    for (int i = r + 1; i < 8; ++i) {
        if (g.getPiece(i, k) == nullptr) {
            v_moves.push_back(std::make_pair(i, k));
        } else {
            if (g.getPiece(i, k)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(i, k));
            }
            break;
        }
    }

    for (int i = k - 1; i >= 0; --i) {
        if (g.getPiece(r, i) == nullptr) {
            v_moves.push_back(std::make_pair(r, i));
        } else {
            if (g.getPiece(r, i)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(r, i));
            }
            break;
        }
    }

    for (int i = k + 1; i < 8; ++i) {
        if (g.getPiece(r, i) == nullptr) {
            v_moves.push_back(std::make_pair(r, i));
        } else {
            if (g.getPiece(r, i)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(r, i));
            }
            break;
        }
    }
    return v_moves;

}

std::vector<std::pair<int,int>> Toren::geldige_zetten_threat(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    std::vector<std::pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (const auto& direction : directions) {
        for (int i = 1; i < 8; ++i) {
            int new_r = r + i * direction.first;
            int new_k = k + i * direction.second;

            // Check if the new position is within the board
            if (new_r >= 0 && new_r < 8 && new_k >= 0 && new_k < 8) {
                SchaakStuk* otherPiece = g.getPiece(new_r, new_k);

                // If the square is empty, add it to the valid moves
                if (otherPiece == nullptr) {
                    v_moves.push_back(std::make_pair(new_r, new_k));
                } else {
                    // If the square is occupied by a piece of the opposite color or a pawn of the same color, add it to the valid moves
                    if (otherPiece->getKleur() == this->getKleur()) {
                        v_moves.push_back(std::make_pair(new_r, new_k));
                    }
                    // Stop checking further squares in this direction
                    break;
                }
            } else {
                // Stop checking further squares in this direction
                break;
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Paard::geldige_zetten(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    std::vector<std::pair<int, int>> moves = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};

    for (const auto& move : moves) {
        int new_r = r + move.first;
        int new_k = k + move.second;

        if (new_r >= 0 && new_r < 8 && new_k >= 0 && new_k < 8) {

            if (g.getPiece(new_r, new_k) == nullptr || g.getPiece(new_r, new_k)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(new_r, new_k));
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Paard::geldige_zetten_threat(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    std::vector<std::pair<int, int>> moves = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};

    for (const auto& move : moves) {
        int new_r = r + move.first;
        int new_k = k + move.second;

        if (new_r >= 0 && new_r < 8 && new_k >= 0 && new_k < 8) {
            SchaakStuk* otherPiece = g.getPiece(new_r, new_k);

            // If the square is empty, add it to the valid moves
            if (otherPiece == nullptr) {
                v_moves.push_back(std::make_pair(new_r, new_k));
            } else {
                // If the square is occupied by a piece of the opposite color or a pawn of the same color, add it to the valid moves
                if (otherPiece->getKleur() == this->getKleur()) {
                    v_moves.push_back(std::make_pair(new_r, new_k));
                }
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Loper::geldige_zetten(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    // Scan the diagonals
    for (int dr = -1; dr <= 1; dr += 2) {
        for (int dk = -1; dk <= 1; dk += 2) {
            int i = r + dr;
            int j = k + dk;
            while (i >= 0 && i < 8 && j >= 0 && j < 8) {
                if (g.getPiece(i, j) == nullptr) {
                    v_moves.push_back(std::make_pair(i, j));
                } else {
                    if (g.getPiece(i, j)->getKleur() != this->getKleur()) {
                        v_moves.push_back(std::make_pair(i, j));
                    }
                    break;
                }
                i += dr;
                j += dk;
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Loper::geldige_zetten_threat(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    // Scan the diagonals
    for (int dr = -1; dr <= 1; dr += 2) {
        for (int dk = -1; dk <= 1; dk += 2) {
            int i = r + dr;
            int j = k + dk;
            while (i >= 0 && i < 8 && j >= 0 && j < 8) {
                SchaakStuk* otherPiece = g.getPiece(i, j);

                // If the square is empty, add it to the valid moves
                if (otherPiece == nullptr) {
                    v_moves.push_back(std::make_pair(i, j));
                } else {
                    // If the square is occupied by a piece of the opposite color or a pawn of the same color, add it to the valid moves
                    if (otherPiece->getKleur() == this->getKleur()) {
                        v_moves.push_back(std::make_pair(i, j));
                    }
                    // Stop checking further squares in this direction
                    break;
                }
                i += dr;
                j += dk;
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Koning::geldige_zetten(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    // waar koning kan gaan in 1 stap
    std::vector<std::pair<int, int>> moves = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

    // check of de koning naar een geldige positie kan gaan
    for (const auto& move : moves) {
        int new_r = r + move.first;
        int new_k = k + move.second;

        // check of de nieuwe positie binnen het bord valt
        if (new_r >= 0 && new_r < 8 && new_k >= 0 && new_k < 8) {

            if (g.getPiece(new_r, new_k) == nullptr || g.getPiece(new_r, new_k)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(new_r, new_k));
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Koning::geldige_zetten_threat(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    // waar koning kan gaan in 1 stap
    std::vector<std::pair<int, int>> moves = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

    // check of de koning naar een geldige positie kan gaan
    for (const auto& move : moves) {
        int new_r = r + move.first;
        int new_k = k + move.second;

        // check of de nieuwe positie binnen het bord valt
        if (new_r >= 0 && new_r < 8 && new_k >= 0 && new_k < 8) {
            SchaakStuk* otherPiece = g.getPiece(new_r, new_k);

            // If the square is empty, add it to the valid moves
            if (otherPiece == nullptr) {
                v_moves.push_back(std::make_pair(new_r, new_k));
            } else {
                // If the square is occupied by a piece of the opposite color or a pawn of the same color, add it to the valid moves
                if (otherPiece->getKleur() == this->getKleur()) {
                    v_moves.push_back(std::make_pair(new_r, new_k));
                }
            }
        }
    }
    return v_moves;
}

std::vector<std::pair<int,int>> Koningin::geldige_zetten(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    for (int i = r - 1; i >= 0; --i) {
        if (g.getPiece(i, k) == nullptr) {
            v_moves.push_back(std::make_pair(i, k));
        } else {
            if (g.getPiece(i, k)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(i, k));
            }
            break;
        }
    }

    for (int i = r + 1; i < 8; ++i) {
        if (g.getPiece(i, k) == nullptr) {
            v_moves.push_back(std::make_pair(i, k));
        } else {
            if (g.getPiece(i, k)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(i, k));
            }
            break;
        }
    }

    for (int i = k - 1; i >= 0; --i) {
        if (g.getPiece(r, i) == nullptr) {
            v_moves.push_back(std::make_pair(r, i));
        } else {
            if (g.getPiece(r, i)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(r, i));
            }
            break;
        }
    }

    for (int i = k + 1; i < 8; ++i) {
        if (g.getPiece(r, i) == nullptr) {
            v_moves.push_back(std::make_pair(r, i));
        } else {
            if (g.getPiece(r, i)->getKleur() != this->getKleur()) {
                v_moves.push_back(std::make_pair(r, i));
            }
            break;
        }
    }

    // Scan the diagonals
    for (int dr = -1; dr <= 1; dr += 2) {
        for (int dk = -1; dk <= 1; dk += 2) {
            int i = r + dr;
            int j = k + dk;
            while (i >= 0 && i < 8 && j >= 0 && j < 8) {
                if (g.getPiece(i, j) == nullptr) {
                    v_moves.push_back(std::make_pair(i, j));
                } else {
                    if (g.getPiece(i, j)->getKleur() != this->getKleur()) {
                        v_moves.push_back(std::make_pair(i, j));
                    }
                    break;
                }
                i += dr;
                j += dk;
            }
        }
    }

    return v_moves;
}

std::vector<std::pair<int,int>> Koningin::geldige_zetten_threat(Game& g)  {
    std::vector<std::pair<int,int>> v_moves;
    int r = g.getPieceRow(this);
    int k = g.getPieceCol(this);

    // The directions to check for valid moves
    std::vector<std::pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

    for (const auto& direction : directions) {
        for (int i = 1; i < 8; ++i) {
            int new_r = r + i * direction.first;
            int new_k = k + i * direction.second;

            // Check if the new position is within the board
            if (new_r >= 0 && new_r < 8 && new_k >= 0 && new_k < 8) {
                SchaakStuk* otherPiece = g.getPiece(new_r, new_k);

                // If the square is empty, add it to the valid moves
                if (otherPiece == nullptr) {
                    v_moves.push_back(std::make_pair(new_r, new_k));
                } else {
                    // If the square is occupied by a piece of the opposite color or a pawn of the same color, add it to the valid moves
                    if (otherPiece->getKleur() == this->getKleur()) {
                        v_moves.push_back(std::make_pair(new_r, new_k));
                    }
                    // Stop checking further squares in this direction
                    break;
                }
            } else {
                // Stop checking further squares in this direction
                break;
            }
        }
    }

    return v_moves;
}



std::pair<int,int> SchaakStuk::getPositie(Game &g){
    return std::make_pair(g.getPieceRow(this), g.getPieceCol(this));
}

std::string Pion::GetName() {
    std::string name = "P";

    if(this->getKleur() == zwart){
        name +="b";
    }else{
        name +="w";
    }
    return name;
}

std::string Toren::GetName() {
    std::string name = "R";

    if(this->getKleur() == zwart){
        name +="b";
    }else{
        name +="w";
    }
    return name;
}

std::string Paard::GetName() {
    std::string name = "N";

    if(this->getKleur() == zwart){
        name +="b";
    }else{
        name +="w";
    }
    return name;
}

std::string Loper::GetName() {
    std::string name = "B";

    if(this->getKleur() == zwart){
        name +="b";
    }else{
        name +="w";
    }
    return name;
}

std::string Koning::GetName() {
    std::string name = "K";

    if(this->getKleur() == zwart){
        name +="b";
    }else{
        name +="w";
    }
    return name;
}

std::string Koningin::GetName() {
    std::string name = "Q";

    if(this->getKleur() == zwart){
        name +="b";
    }else{
        name +="w";
    }
    return name;
}




