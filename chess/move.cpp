#include "move.h"

Move::Move(Coordinate start, Coordinate end) :
    startingCoordinate(start), 
    endingCoordinate(end),
    promotionPiece(std::nullopt) {}

Move::Move(Coordinate start, Coordinate end, Piece::Type promotionPiece) :
    startingCoordinate(start),
    endingCoordinate(end),
    promotionPiece(promotionPiece) {}

Coordinate Move::getStart() {return this->startingCoordinate;}
Coordinate Move::getEnd() {return this->endingCoordinate;}
std::optional<Piece::Type> Move::getPromotionPiece() {
    return this->promotionPiece;
}

bool Move::isPromotion() {
    return promotionPiece.has_value();
}
