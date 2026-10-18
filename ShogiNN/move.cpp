#include "move.h"
#include "piece.h"

bool Move::canPromote(Piece* movingPiece) {
    if (movingPiece->getIsWhite()) {
        if (movingPiece->getCanPromote() && (posTo.getRow() == 6 || posTo.getRow() == 7 || posTo.getRow() == 8
                                            || posFrom.getRow() == 6 || posFrom.getRow() == 7 || posFrom.getRow() == 8)) {
            return true;
        }
    }
    else {
        if (movingPiece->getCanPromote() && (posTo.getRow() == 0 || posTo.getRow() == 1 || posTo.getRow() == 2
                                            || posFrom.getRow() == 0 || posFrom.getRow() == 1 || posFrom.getRow() == 2)) {
            return true;
        }
    }
    return false;
}

//bool Move::mustPromote(Piece* movingPiece) {
//    if ((movingPiece->getIsWhite() && ((dynamic_cast<Pawn*>(movingPiece) && posTo.row == 8) || (dynamic_cast<Lance*>(movingPiece) &&
//         posTo.row == 8) || (dynamic_cast<Knight*>(movingPiece) && (posTo.row == 8 || posTo.row == 7))))
//        || ((!movingPiece->getIsWhite()) && ((dynamic_cast<Pawn*>(movingPiece) && posTo.row == 0) || (dynamic_cast<Lance*>(movingPiece) &&
//         posTo.row == 0) || (dynamic_cast<Knight*>(movingPiece) && (posTo.row == 0 || posTo.row == 1))))) {
//        return true;
//    }
//    return false;
//}