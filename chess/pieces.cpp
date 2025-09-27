#include "pieces.h"

#include <stdexcept>

Pawn::Pawn(Color color) : Piece(color) {}

std::string Pawn::getPicture() {
    return std::string{""}; //TODO
}

Piece::Type Pawn::getType() {
    return Piece::Type::PAWN;
}

std::vector<Coordinate> Pawn::getMovableSquares(Coordinate start) {
    std::vector<Coordinate> squares;

    if (getColor() == WHITE) {
        squares.push_back(*start.getNorth());
        if (start.getNorthWest())
            squares.push_back(*start.getNorthWest());
        if (start.getNorthEast())
            squares.push_back(*start.getNorthEast());
        if (start.getRank() == 1) 
            squares.push_back(*start.getNorth()->getNorth());
    }
    if (getColor() == BLACK) {
        squares.push_back(*start.getSouth());
        if (start.getSouthWest())
            squares.push_back(*start.getSouthWest());
        if (start.getSouthEast())
            squares.push_back(*start.getSouthEast());
        if (start.getRank() == 6) 
            squares.push_back(*start.getSouth()->getSouth());
    }

    return squares;
}

char Pawn::getFENSymbol() {
    return this->getColor() == Color::WHITE ? 'P' : 'p';
}

std::u8string Pawn::getUnicodeSymbol() {
    return getColor() == Color::WHITE ? u8"\u2659" : u8"u\u265f";
}

King::King(Color color) : Piece(color) {}

std::string King::getPicture() {
    return "";
}

Piece::Type King::getType() {
    return Type::KING;
}

std::vector<Coordinate> King::getMovableSquares(Coordinate start) {
    std::vector<Coordinate> squares;
    if (start.getNorth()) squares.push_back(*start.getNorth());
    if (start.getNorthEast()) squares.push_back(*start.getNorthEast());
    if (start.getEast()) squares.push_back(*start.getEast());
    if (start.getSouthEast()) squares.push_back(*start.getSouthEast());
    if (start.getSouth()) squares.push_back(*start.getSouth());
    if (start.getSouthWest()) squares.push_back(*start.getSouthWest());
    if (start.getWest()) squares.push_back(*start.getWest());
    if (start.getNorthWest()) squares.push_back(*start.getNorthWest());

    if (getColor() == Color::WHITE && start == Coordinate::fromAlgebraic("e1")) {
        squares.push_back(Coordinate::fromAlgebraic("c1"));
        squares.push_back(Coordinate::fromAlgebraic("g1"));
    }

    if (getColor() == Color::BLACK && start == Coordinate::fromAlgebraic("e8")) {
        squares.push_back(Coordinate::fromAlgebraic("c8"));
        squares.push_back(Coordinate::fromAlgebraic("g8"));
    }

    return squares;
}

char King::getFENSymbol() {
    return getColor() == WHITE ? 'K' : 'k';
}

std::u8string King::getUnicodeSymbol() {
    return getColor() == WHITE ? u8"\u2654" : u8"\u265a";
}

Queen::Queen(Color color) : Piece(color) {}

std::string Queen::getPicture() {
    return "";
}

Piece::Type Queen::getType() {
    return Type::QUEEN;
}

std::vector<Coordinate> Queen::getMovableSquares(Coordinate start) {
    std::vector<Coordinate> squares;

    Coordinate c = start;
    while (c.getNorth()) {
        c = *c.getNorth();
        squares.push_back(c);
    }

    c = start;
    while (c.getEast()) {
        c = *c.getEast();
        squares.push_back(c);
    }

    c = start;
    while(c.getSouth()) {
        c = *c.getSouth();
        squares.push_back(c);
    }

    c = start;
    while(c.getWest()) {
        c = *c.getWest();
        squares.push_back(c);
    }

    c = start;
    while(c.getNorthEast()) {
        c = *c.getNorthEast();
        squares.push_back(c);
    }

    c = start;
    while(c.getSouthEast()) {
        c = *c.getSouthEast();
        squares.push_back(c);
    }

    c = start;
    while(c.getSouthWest()) {
        c = *c.getSouthWest();
        squares.push_back(c);
    }

    c = start;
    while(c.getNorthWest()) {
        c = *c.getNorthWest();
        squares.push_back(c);
    }

    return squares;
}

char Queen::getFENSymbol() {
    return getColor() == WHITE ? 'Q' : 'q';
}

std::u8string Queen::getUnicodeSymbol() {
    return getColor() == WHITE ? u8"\u2655" : u8"\u265b";
}

Bishop::Bishop(Color color) : Piece(color) {}

std::string Bishop::getPicture() {
    return "";
}

Piece::Type Bishop::getType() {
    return Type::BISHOP;
}

std::vector<Coordinate> Bishop::getMovableSquares(Coordinate start) {
    std::vector<Coordinate> squares;

    Coordinate c = start;
    while(c.getNorthEast()) {
        c = *c.getNorthEast();
        squares.push_back(c);
    }

    c = start;
    while(c.getSouthEast()) {
        c = *c.getSouthEast();
        squares.push_back(c);
    }

    c = start;
    while(c.getSouthWest()) {
        c = *c.getSouthWest();
        squares.push_back(c);
    }

    c = start;
    while(c.getNorthWest()) {
        c = *c.getNorthWest();
        squares.push_back(c);
    }

    return squares;
}

char Bishop::getFENSymbol() {
    return getColor() == WHITE ? 'B' : 'b';
}

std::u8string Bishop::getUnicodeSymbol() {
    return getColor() == WHITE ? u8"\u2657" : u8"\u265d";
}

Knight::Knight(Color color) : Piece(color) {}

std::string Knight::getPicture() {
    return "";
}

Piece::Type Knight::getType() {
    return Type::KNIGHT;
}

std::vector<Coordinate> Knight::getMovableSquares(Coordinate start) {
    std::vector<Coordinate> squares;

    if (start.getFile() <= 6 && start.getRank() <= 5) 
        squares.push_back(Coordinate{start.getFile() + 1, start.getRank() + 2});
    
    if (start.getFile() <= 5 && start.getRank() <= 6)
        squares.push_back(Coordinate{start.getFile() + 2, start.getRank() + 1});

    if (start.getFile() <= 5 && start.getRank() >= 1)
        squares.push_back(Coordinate{start.getFile() + 2, start.getRank() - 1});
    
    if (start.getFile() <= 6 && start.getRank() >= 2)
        squares.push_back(Coordinate{start.getFile() + 1, start.getRank() - 2});
    
    if (start.getFile() >= 1 && start.getRank() >= 2)
        squares.push_back(Coordinate{start.getFile() - 1, start.getRank() - 2});
    
    if (start.getFile() >= 2 && start.getRank() >= 1)
        squares.push_back(Coordinate{start.getFile() - 2, start.getRank() - 1});
    
    if (start.getFile() >= 2 && start.getRank() <= 6)
        squares.push_back(Coordinate{start.getFile() - 2, start.getRank() + 1});
    
    if (start.getFile() >= 1 && start.getRank() <= 5)
        squares.push_back(Coordinate{start.getFile() - 1, start.getRank() + 2});

    return squares;
}

char Knight::getFENSymbol() {
    return getColor() == WHITE ? 'N' : 'n';
}

std::u8string Knight::getUnicodeSymbol() {
    return getColor() == WHITE ? u8"\u2658" : u8"\u265e";
}

Rook::Rook(Color color) : Piece(color) {}

std::string Rook::getPicture() {
    return "";
}

Piece::Type Rook::getType() {
    return Type::ROOK;
}

std::vector<Coordinate> Rook::getMovableSquares(Coordinate start) {

    std::vector<Coordinate> squares;

    Coordinate c = start;
    while (c.getNorth()) {
        c = *c.getNorth();
        squares.push_back(c);
    }

    c = start;
    while (c.getEast()) {
        c = *c.getEast();
        squares.push_back(c);
    }

    c = start;
    while(c.getSouth()) {
        c = *c.getSouth();
        squares.push_back(c);
    }

    c = start;
    while(c.getWest()) {
        c = *c.getWest();
        squares.push_back(c);
    }

    return squares;
}

char Rook::getFENSymbol() {
    return getColor() == WHITE ? 'R' : 'r';
}

std::u8string Rook::getUnicodeSymbol() {
    return getColor() == WHITE ? u8"\u2656" : u8"\u265c";
}

std::shared_ptr<Piece> PieceFactory::fromAscii(char asciiChar, Piece::Color color) {
    switch(asciiChar) {
        case 'P':
            return std::make_shared<Pawn>(color); break;
        case 'K':
            return std::make_shared<King>(color); break;
        case 'Q':
            return std::make_shared<Queen>(color); break;
        case 'R':
            return std::make_shared<Rook>(color); break;
        case 'B':
            return std::make_shared<Bishop>(color); break;
        case 'N':
            return std::make_shared<Knight>(color); break;
    }
    throw std::invalid_argument("No valid piece character");
}

std::shared_ptr<Piece> PieceFactory::fromFENChar(char fenChar) {
    switch(fenChar) {
        case 'P':
            return std::make_shared<Pawn>(Piece::Color::WHITE); break;
        case 'p':
            return std::make_shared<Pawn>(Piece::Color::BLACK); break;
        case 'K':
            return std::make_shared<King>(Piece::Color::WHITE); break;
        case 'k':
            return std::make_shared<King>(Piece::Color::BLACK); break;
        case 'Q':
            return std::make_shared<Queen>(Piece::Color::WHITE); break;
        case 'q':
            return std::make_shared<Queen>(Piece::Color::BLACK); break;
        case 'R':
            return std::make_shared<Rook>(Piece::Color::WHITE); break;
        case 'r':
            return std::make_shared<Rook>(Piece::Color::BLACK); break;
        case 'B':
            return std::make_shared<Bishop>(Piece::Color::WHITE); break;
        case 'b':
            return std::make_shared<Bishop>(Piece::Color::BLACK); break;
        case 'N':
            return std::make_shared<Knight>(Piece::Color::WHITE); break;
        case 'n':
            return std::make_shared<Knight>(Piece::Color::BLACK); break;

    }
    throw std::invalid_argument("No valid piece character");
}