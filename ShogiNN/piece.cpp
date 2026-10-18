#include "piece.h"
#include "board.h"

/*********************************************
* EXECUTE MOVE
* Executes a move. Has two versions, one for
* the neural network and one human players.
**********************************************/
bool Piece::executeMoveNet(Position& posTo, Board& b) {
   // Handle illegal moves here.
   if (!b.board[posTo.getRow()][posTo.getCol()]->isEmpty()) {
      b.board[posTo.getRow()][posTo.getCol()]->capture(b);
   }
   b.board[posTo.getRow()][posTo.getCol()] = this;
   b.board[pos.getRow()][pos.getCol()] = new Empty(); // I should implement singleton for Empty.
   pos = posTo;
   // Promotion check would go here.
   return true;
}

/*********************************************
* CAPTURE
* Allows a piece to be captured.
**********************************************/
void Piece::capture(Board& b) {
   isWhite = !isWhite;
   pos = Position(9, 9);
   demote(b);
}

/*********************************************
* TESTPIECE
* A piece used to test the neural network
**********************************************/
std::list<Move> TestPiece::getMoves(std::list<Move> moves, Board& b) {
   // For testing purposes, this piece can move to any adjacent square.
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
         if (dr == 0 && dc == 0) continue; // Skip the current position

         Position newPos(row + dr, col + dc);
         if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
                                                : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
                                                || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
            moves.push_back(Move(getPosition(), newPos, this));
         }
      }
   }
   return moves;
}

/*********************************************
* KING
* The King.
***********************************************/
std::list<Move> King::getMoves(std::list<Move> moves, Board& b)
{
   return moves;
}

