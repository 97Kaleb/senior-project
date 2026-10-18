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
   bool canPromote(Piece* movingPiece);
   bool mustPromote(Piece* movingPiece);
};