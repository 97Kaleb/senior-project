#pragma once
#include <list>
#include "position.h"
#include "move.h"
class Piece;

class Board {
public:
   // Attributes
   Piece* board[9][9];
   Piece* pieces[40];
   std::list<Move> getLegalMoves(bool isWhite);

   // Constructors
   Board();

   // Getters
   void printBoard();
};