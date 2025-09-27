#ifndef PIECES_H
#define PIECES_H

#include "piece.h"
#include "move.h"

class Pawn : public Piece {
public:
    explicit Pawn(Piece::Color color);
    std::string getPicture() override;
    Piece::Type getType() override;
    std::vector<Coordinate> getMovableSquares(Coordinate start) override;
    char getFENSymbol() override;
    std::u8string getUnicodeSymbol() override;
};

class King : public Piece {
public:
    explicit King(Piece::Color color);
    std::string getPicture() override;
    Piece::Type getType() override;
    std::vector<Coordinate> getMovableSquares(Coordinate start) override;
    char getFENSymbol() override;
    std::u8string getUnicodeSymbol() override;
};

class Queen : public Piece {
public:
    explicit Queen(Piece::Color color);
    std::string getPicture() override;
    Piece::Type getType() override;
    std::vector<Coordinate> getMovableSquares(Coordinate start) override;
    char getFENSymbol() override;
    std::u8string getUnicodeSymbol() override;
};

class Bishop : public Piece {
public:
    explicit Bishop(Piece::Color color);
    std::string getPicture() override;
    Piece::Type getType() override;
    std::vector<Coordinate> getMovableSquares(Coordinate start) override;
    char getFENSymbol() override;
    std::u8string getUnicodeSymbol() override;
};

class Knight : public Piece {
public:
    explicit Knight(Piece::Color color);
    std::string getPicture() override;
    Piece::Type getType() override;
    std::vector<Coordinate> getMovableSquares(Coordinate start) override;
    char getFENSymbol() override;
    std::u8string getUnicodeSymbol() override;
};

class Rook : public Piece {
public:
    explicit Rook(Piece::Color color);
    std::string getPicture() override;
    Piece::Type getType() override;
    std::vector<Coordinate> getMovableSquares(Coordinate start) override;
    char getFENSymbol() override;
    std::u8string getUnicodeSymbol() override;
};

class PieceFactory {
public:
    static std::shared_ptr<Piece> fromAscii(char asciiChar, Piece::Color color);
    static std::shared_ptr<Piece> fromFENChar(char fenChar);
};

#endif