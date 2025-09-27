#ifndef POSITION_H
#define POSITION_H

#include <array>
#include <optional>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

#include "piece.h"
#include "move.h"
#include "coordinate.h"

class Position
{
public:
    static Position initial();
    Position makeMove(Move move);
    bool isLegalMove(Move move);
    std::vector<Move> getLegalMoves();
    bool isCheck(Piece::Color color);
    bool isCheckmate();
    static Position fromFEN(std::string fen);
    std::string toFEN();
    std::string moveToAlgebraic(Move move);
    Move algebraicToMove(std::string notation);
    void printUnicodeBoard();

private:
    std::unordered_map<Coordinate, std::shared_ptr<Piece>> pieces;
    Piece::Color whoToMove;
    bool whiteCanCastleLong;
    bool whiteCanCastleShort;
    bool blackCanCastleLong;
    bool blackCanCastleShort;
    std::optional<Coordinate> enPassantSquare;
    int halfMoveClock; // half moves since last capture or pawn advance
    int moveNumber; // starts at 1, incremented after black move

    Position();
    void disableWhiteCastling();
    void disableBlackCastling();
    std::optional<std::reference_wrapper<Piece>>getSquare(const Coordinate& coord);
    void movePiece(const Coordinate& from, const Coordinate& to);
    Coordinate getKingPosition(Piece::Color color);
    std::vector<Coordinate> getAttackedSquares(const Coordinate& coord);
    bool isWhiteShortCastling(Move move);
    bool isWhiteLongCastling(Move move);
    bool isBlackShortCastling(Move move);
    bool isBlackLongCastling(Move move);
    bool isCastling(Move move);
};

#endif // POSITION_H
