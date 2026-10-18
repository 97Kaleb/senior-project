#include "board.h"
#include "piece.h"
#include <iostream>

/*******************************************
 * CONSTRUCTOR
 * Initializes the board with pieces in
 * their starting positions.
 ********************************************/
Board::Board() {
   Empty* empty = new Empty();
   board[0][0] = new TestPiece(true, Position(0, 0)); // Lance
   board[0][1] = new TestPiece(true, Position(0, 1)); // Knight
   board[0][2] = new TestPiece(true, Position(0, 2)); // Silver General
   board[0][3] = new TestPiece(true, Position(0, 3)); // Gold General
   board[0][4] = new TestPiece(true, Position(0, 4)); // King
   board[0][5] = new TestPiece(true, Position(0, 5)); // Gold General
   board[0][6] = new TestPiece(true, Position(0, 6)); // Silver General
   board[0][7] = new TestPiece(true, Position(0, 7)); // Knight
   board[0][8] = new TestPiece(true, Position(0, 8)); // Lance
   board[1][0] = empty;
   board[1][1] = new TestPiece(true, Position(1, 1)); // Rook
   board[1][2] = empty;
   board[1][3] = empty;
   board[1][4] = empty;
   board[1][5] = empty;
   board[1][6] = empty;
   board[1][7] = new TestPiece(true, Position(1, 7)); // Bishop
   board[1][8] = empty;
   board[2][0] = new TestPiece(true, Position(2, 0)); // Pawn
   board[2][1] = new TestPiece(true, Position(2, 1)); // Pawn
   board[2][2] = new TestPiece(true, Position(2, 2)); // Pawn
   board[2][3] = new TestPiece(true, Position(2, 3)); // Pawn
   board[2][4] = new TestPiece(true, Position(2, 4)); // Pawn
   board[2][5] = new TestPiece(true, Position(2, 5)); // Pawn
   board[2][6] = new TestPiece(true, Position(2, 6)); // Pawn
   board[2][7] = new TestPiece(true, Position(2, 7)); // Pawn
   board[2][8] = new TestPiece(true, Position(2, 8)); // Pawn
   board[3][0] = empty;
   board[3][1] = empty;
   board[3][2] = empty;
   board[3][3] = empty;
   board[3][4] = empty;
   board[3][5] = empty;
   board[3][6] = empty;
   board[3][7] = empty;
   board[3][8] = empty;
   board[4][0] = empty;
   board[4][1] = empty;
   board[4][2] = empty;
   board[4][3] = empty;
   board[4][4] = empty;
   board[4][5] = empty;
   board[4][6] = empty;
   board[4][7] = empty;
   board[4][8] = empty;
   board[5][0] = empty;
   board[5][1] = empty;
   board[5][2] = empty;
   board[5][3] = empty;
   board[5][4] = empty;
   board[5][5] = empty;
   board[5][6] = empty;
   board[5][7] = empty;
   board[5][8] = empty;
   board[6][0] = new TestPiece(false, Position(6, 0)); // Pawn
   board[6][1] = new TestPiece(false, Position(6, 1)); // Pawn
   board[6][2] = new TestPiece(false, Position(6, 2)); // Pawn
   board[6][3] = new TestPiece(false, Position(6, 3)); // Pawn
   board[6][4] = new TestPiece(false, Position(6, 4)); // Pawn
   board[6][5] = new TestPiece(false, Position(6, 5)); // Pawn
   board[6][6] = new TestPiece(false, Position(6, 6)); // Pawn
   board[6][7] = new TestPiece(false, Position(6, 7)); // Pawn
   board[6][8] = new TestPiece(false, Position(6, 8)); // Pawn
   board[7][0] = empty;
   board[7][1] = new TestPiece(false, Position(7, 1)); // Bishop
   board[7][2] = empty;
   board[7][3] = empty;
   board[7][4] = empty;
   board[7][5] = empty;
   board[7][6] = empty;
   board[7][7] = new TestPiece(false, Position(7, 7)); // Rook
   board[7][8] = empty;
   board[8][0] = new TestPiece(false, Position(8, 0)); // Lance
   board[8][1] = new TestPiece(false, Position(8, 1)); // Knight
   board[8][2] = new TestPiece(false, Position(8, 2)); // Silver General
   board[8][3] = new TestPiece(false, Position(8, 3)); // Gold General
   board[8][4] = new TestPiece(false, Position(8, 4)); // King
   board[8][5] = new TestPiece(false, Position(8, 5)); // Gold General
   board[8][6] = new TestPiece(false, Position(8, 6)); // Silver General
   board[8][7] = new TestPiece(false, Position(8, 7)); // Knight
   board[8][8] = new TestPiece(false, Position(8, 8)); // Lance

   int n = 0;
   for (int r = 0; r < 9; ++r) {
      for (int c = 0; c < 9; ++c) {
         if (board[r][c] != empty) {
            pieces[n++] = board[r][c];
         }
      }
   }
}

/*******************************************
 * GET LEGAL MOVES
 * Returns a list of all legal moves for
 * the specified color.
 ********************************************/
std::list<Move> Board::getLegalMoves(bool isWhite) {
   std::list<Move> legalMoves;
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p->getIsWhite() == isWhite && p->getPosition().isValid()) {
         legalMoves = p->getMoves(legalMoves, *this);
      }
   }
   // This is where legal drops would be calculated and added to the list.
   return legalMoves;
}

/*********************************************
 * PRINT BOARD
 * Prints an ASCII view of the 9x9 Shogi board.
 *********************************************/
void Board::printBoard() {
   std::cout << "\n      0    1    2    3    4    5    6    7    8   (col)\n";
   std::cout << "   +----+----+----+----+----+----+----+----+----+\n";
   for (int r = 0; r < 9; ++r) {
      std::cout << " " << r << " |";
      for (int c = 0; c < 9; ++c) {
         Piece* p = board[r][c];
         if (p->isEmpty()) {
            std::cout << " .. |";
         }
         else {
            char color = p->getIsWhite() ? 'W' : 'B';
            std::cout << " " << color << "T |";
         }
      }
      std::cout << "\n   +----+----+----+----+----+----+----+----+----+\n";
   }
   std::cout << std::endl;
}