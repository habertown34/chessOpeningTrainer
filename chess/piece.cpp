#include "piece.h"
#include <stdexcept>

Piece::Piece(Color color) : color(color) {}

Piece::~Piece() = default;

Piece::Color Piece::getColor() {
    return this->color;
}

char getAsciiSymbol(Piece::Type type) {
    switch (type) {
        case Piece::Type::BISHOP: return 'B';
        case Piece::Type::KING: return 'K';
        case Piece::Type::KNIGHT: return 'N';
        case Piece::Type::PAWN: return 'P';
        case Piece::Type::QUEEN: return 'Q';
        case Piece::Type::ROOK: return 'R';
    }
    return ' ';
}

Piece::Type fromAsciiSymbol(char symbol) {
    switch (symbol) {
        case 'Q': return Piece::Type::QUEEN;
        case 'R': return Piece::Type::ROOK;
        case 'B': return Piece::Type::BISHOP;
        case 'N': return Piece::Type::KNIGHT;
        case 'K': return Piece::Type::KING;
        case 'P': return Piece::Type::PAWN;
    }
    throw std::invalid_argument("No valid piece symbol");
}