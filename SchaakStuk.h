//  Student:
//  Rolnummer:
//  Opmerkingen: (bvb aanpassingen van de opgave)
//

#ifndef SCHAKEN_SCHAAKSTUK_H
#define SCHAKEN_SCHAAKSTUK_H
#include <guicode/chessboard.h>
#include <utility>

class Game;

enum zw{zwart,wit};

class SchaakStuk {
public:
    SchaakStuk(zw kleur): kleur(kleur) {}

    virtual Piece piece() const=0;      // Verander deze functie niet!
                                        // Deze functie wordt gebruikt door
                                        // setItem(x,y,SchaakStuk*) van
                                        // SchaakGUI

    zw getKleur() const { return kleur; }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) = 0;
    std::pair<int,int> getPositie(Game &g);
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) = 0;
    virtual std::string GetName() = 0;
private:
    zw kleur;
};

class Pion:public SchaakStuk {
public:
    Pion(zw kleur):SchaakStuk(kleur) {}
    virtual Piece piece() const override {
        return Piece(Piece::Pawn,getKleur()==wit?Piece::White:Piece::Black);
    }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) override;
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) override;
    virtual std::string GetName() override;
private:
    std::string name = "R";
};

class Toren:public SchaakStuk {
public:
    Toren(zw kleur):SchaakStuk(kleur) {}

    Piece piece() const override {
        return Piece(Piece::Rook,getKleur()==wit?Piece::White:Piece::Black);
    }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) override;
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) override;
    virtual std::string GetName() override;


};

class Paard:public SchaakStuk {

public:
    Paard(zw kleur):SchaakStuk(kleur) {}

    Piece piece() const override {
        return Piece(Piece::Knight,getKleur()==wit?Piece::White:Piece::Black);
    }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) override;
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) override;
    virtual std::string GetName() override;

};

class Loper:public SchaakStuk {
public:
    Loper(zw kleur):SchaakStuk(kleur) {}

    Piece piece() const override {
        return Piece(Piece::Bishop,getKleur()==wit?Piece::White:Piece::Black);
    }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) override;
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) override;
    virtual std::string GetName() override;

};

class Koning:public SchaakStuk {

public:
    Koning(zw kleur):SchaakStuk(kleur) {}

    Piece piece() const override {
        return Piece(Piece::King,getKleur()==wit?Piece::White:Piece::Black);
    }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) override;
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) override;
    virtual std::string GetName() override;

};

class Koningin:public SchaakStuk {
public:
    Koningin(zw kleur):SchaakStuk(kleur) {}

    Piece piece() const override {
        return Piece(Piece::Queen,getKleur()==wit?Piece::White:Piece::Black);
    }
    virtual std::vector<std::pair<int,int>> geldige_zetten(Game& g) override;
    virtual std::vector<std::pair<int,int>> geldige_zetten_threat(Game& g) override;
    virtual std::string GetName() override;

};

#endif //SCHAKEN_SCHAAKSTUK_H
