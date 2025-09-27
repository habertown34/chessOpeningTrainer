#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <vector>
#include <memory>

#include "coordinate.h"

class Piece
{
public:
    enum Color {
        WHITE,
        BLACK
    };

    enum Type {
        KING,
        QUEEN,
        ROOK,
        BISHOP,
        KNIGHT,
        PAWN
    };

    explicit Piece(Color color);
    virtual ~Piece();

    virtual std::string getPicture() = 0;
    virtual Type getType() = 0;
    virtual Color getColor();
    virtual std::vector<Coordinate> getMovableSquares(Coordinate start) = 0;
    virtual char getFENSymbol() = 0;
    virtual std::u8string getUnicodeSymbol() = 0;
private:
    Color color;
};

char getAsciiSymbol(Piece::Type type);
Piece::Type fromAsciiSymbol(char symbol);

#endif // PIECE_H
