#include <iostream>
#include "position.h"
#include "move.h"
#include "pieces.h"

int main() {
    Position p = Position::fromFEN("rnb1kbnr/ppp2pp1/7p/3pp3/4P2q/2N2P2/PPPPN1PP/R1BQKB1R w KQkq - 1 5");
    p.printUnicodeBoard();
    auto legalMoves = p.getLegalMoves();
    for (Move move : legalMoves) {
        std::cout << p.moveToAlgebraic(move) << std::endl;
    }
    std::cout << p.toFEN() << std::endl;
    return 0;
}