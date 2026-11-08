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

   // Constructors
   Board();

   // Setters
   void replacePiece(int id, Piece* newPiece);

   // Getters
   void printBoard();
   void printCaptured(bool isWhite);
   bool hasPawnInCol(int col, bool isWhite) const;
   Position getKingPosition(bool isWhite) const;
   bool isInCheck(bool isWhite);
   bool doesMoveLeaveKingInCheck(const Move& move, bool isWhite);
   bool uchifuzume(const Move& move, bool isWhite);
   bool isCheckmate(bool isWhite);
   bool isStalemate(bool isWhite);
   std::list<Move> getPseudoLegalMoves(bool isWhite);
   std::list<Move> getLegalMoves(bool isWhite);
   std::list<Piece*> getCaptured(bool isWhite);
};