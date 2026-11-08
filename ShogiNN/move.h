#pragma once
#include "position.h"
class Piece;

class Move {
public:
   // Attributes
   Position posFrom;
   Position posTo;
   Piece* piece;

   // Constructors
   Move(Position posFrom, Position posTo, Piece* piece) : posFrom(posFrom), posTo(posTo), piece(piece) {};

   // Getters
   bool canPromote(Piece* movingPiece = nullptr);
   bool mustPromote(Piece* movingPiece = nullptr);
   bool isDrop() const {return !posFrom.isValid() || (posFrom.getRow() == 9 && posFrom.getCol() == 9);}
};