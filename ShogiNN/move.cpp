#include "move.h"
#include "piece.h"

/*********************************************
 * CAN PROMOTE
 * Checks if the move allows optional promotion.
 * Allowed if the piece can promote and either
 * the origin or destination row is in the last 3 rows.
 *********************************************/
bool Move::canPromote(Piece* movingPiece) {
   if (movingPiece == nullptr) {
      movingPiece = piece;
   }
   if (movingPiece == nullptr || !movingPiece->getCanPromote() || movingPiece->getIsPromoted() || 
                                 movingPiece->getSymbol() == " B K " || movingPiece->getSymbol() == " W K " || 
                                 movingPiece->getSymbol() == " B G " || movingPiece->getSymbol() == " W G ") {
      return false;
   }

   int toRow = posTo.getRow();
   int fromRow = posFrom.isValid() ? posFrom.getRow() : -1;
   if (movingPiece->getIsWhite()) {
      return (toRow >= 6 && toRow <= 8) || (fromRow >= 6 && fromRow <= 8);
   }
   else {
      return (toRow >= 0 && toRow <= 2) || (fromRow >= 0 && fromRow <= 2);
   }
}

/*********************************************
 * MUST PROMOTE
 * Checks if promotion is mandatory.
 * Mandatory for Pawns and Lances on the final row,
 * and for Knights on the last 2 rows.
 *********************************************/
bool Move::mustPromote(Piece* movingPiece) {
   if (movingPiece == nullptr) {
      movingPiece = piece;
   }
   if (movingPiece == nullptr || !movingPiece->getCanPromote()) {
      return false;
   }

   int toRow = posTo.getRow();
   bool isWhite = movingPiece->getIsWhite();

   bool isPawn   = (dynamic_cast<Pawn*>(movingPiece)   != nullptr);
   bool isLance  = (dynamic_cast<Lance*>(movingPiece)  != nullptr);
   bool isKnight = (dynamic_cast<Knight*>(movingPiece) != nullptr);

   if (isWhite) {
      if ((isPawn || isLance) && toRow == 8) {
         return true;
      }
      if (isKnight && (toRow == 7 || toRow == 8)) {
         return true;
      }
   }
   else {
      if ((isPawn || isLance) && toRow == 0) {
         return true;
      }
      if (isKnight && (toRow == 0 || toRow == 1)) {
         return true;
      }
   }
   return false;
}