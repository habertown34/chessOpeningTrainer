#ifndef MOVE_H
#define MOVE_H

#include <optional>

#include "piece.h"
#include "coordinate.h"

class Move
{
public:
    Move(Coordinate start, Coordinate end);
    Move(Coordinate start, Coordinate end, Piece::Type promotionPiece);
    Coordinate getStart();
    Coordinate getEnd();
    std::optional<Piece::Type> getPromotionPiece();
    bool isPromotion();
private:
    Coordinate startingCoordinate;
    Coordinate endingCoordinate;
    std::optional<Piece::Type> promotionPiece;
};

#endif // MOVE_H
