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
   board[0][0] = new Lance(true,  Position(0, 0)); // Lance
   board[0][1] = new Knight(true, Position(0, 1)); // Knight
   board[0][2] = new Silver(true, Position(0, 2)); // Silver General
   board[0][3] = new Gold(true,   Position(0, 3)); // Gold General
   board[0][4] = new King(true,   Position(0, 4)); // King
   board[0][5] = new Gold(true,   Position(0, 5)); // Gold General
   board[0][6] = new Silver(true, Position(0, 6)); // Silver General
   board[0][7] = new Knight(true, Position(0, 7)); // Knight
   board[0][8] = new Lance(true,  Position(0, 8)); // Lance
   board[1][0] = empty;
   board[1][1] = new Rook(true,   Position(1, 1)); // Rook
   board[1][2] = empty;
   board[1][3] = empty;
   board[1][4] = empty;
   board[1][5] = empty;
   board[1][6] = empty;
   board[1][7] = new Bishop(true, Position(1, 7)); // Bishop
   board[1][8] = empty;
   board[2][0] = new Pawn(true,   Position(2, 0)); // Pawn
   board[2][1] = new Pawn(true,   Position(2, 1)); // Pawn
   board[2][2] = new Pawn(true,   Position(2, 2)); // Pawn
   board[2][3] = new Pawn(true,   Position(2, 3)); // Pawn
   board[2][4] = new Pawn(true,   Position(2, 4)); // Pawn
   board[2][5] = new Pawn(true,   Position(2, 5)); // Pawn
   board[2][6] = new Pawn(true,   Position(2, 6)); // Pawn
   board[2][7] = new Pawn(true,   Position(2, 7)); // Pawn
   board[2][8] = new Pawn(true,   Position(2, 8)); // Pawn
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
   board[6][0] = new Pawn(false,   Position(6, 0)); // Pawn
   board[6][1] = new Pawn(false,   Position(6, 1)); // Pawn
   board[6][2] = new Pawn(false,   Position(6, 2)); // Pawn
   board[6][3] = new Pawn(false,   Position(6, 3)); // Pawn
   board[6][4] = new Pawn(false,   Position(6, 4)); // Pawn
   board[6][5] = new Pawn(false,   Position(6, 5)); // Pawn
   board[6][6] = new Pawn(false,   Position(6, 6)); // Pawn
   board[6][7] = new Pawn(false,   Position(6, 7)); // Pawn
   board[6][8] = new Pawn(false,   Position(6, 8)); // Pawn
   board[7][0] = empty;
   board[7][1] = new Bishop(false, Position(7, 1)); // Bishop
   board[7][2] = empty;
   board[7][3] = empty;
   board[7][4] = empty;
   board[7][5] = empty;
   board[7][6] = empty;
   board[7][7] = new Rook(false,   Position(7, 7)); // Rook
   board[7][8] = empty;
   board[8][0] = new Lance(false,  Position(8, 0)); // Lance
   board[8][1] = new Knight(false, Position(8, 1)); // Knight
   board[8][2] = new Silver(false, Position(8, 2)); // Silver General
   board[8][3] = new Gold(false,   Position(8, 3)); // Gold General
   board[8][4] = new King(false,   Position(8, 4)); // King
   board[8][5] = new Gold(false,   Position(8, 5)); // Gold General
   board[8][6] = new Silver(false, Position(8, 6)); // Silver General
   board[8][7] = new Knight(false, Position(8, 7)); // Knight
   board[8][8] = new Lance(false,  Position(8, 8)); // Lance

   int n = 0;
   for (int r = 0; r < 9; ++r) {
      for (int c = 0; c < 9; ++c) {
         if (board[r][c] != empty) {
            board[r][c]->setId(n);
            pieces[n++] = board[r][c];
         }
      }
   }
}

/*********************************************
 * PRINT BOARD
 * Prints an ASCII view of the 9x9 Shogi board.
 *********************************************/
void Board::printBoard() {
   std::cout << "\n";
   printCaptured(true);
   std::cout << "\n      0     1     2     3     4     5     6     7     8\n";
   std::cout << "   +-----+-----+-----+-----+-----+-----+-----+-----+-----+\n";
   for (int r = 0; r < 9; ++r) {
      std::cout << " " << r << " |";
      for (int c = 0; c < 9; ++c) {
         Piece* p = board[r][c];
         if (p->isEmpty()) {
            std::cout << " . . |";
         }
         else {
            std::cout << p->getSymbol() << "|";
            // char color = p->getIsWhite() ? 'W' : 'B';
            // std::cout << " " << color << "T |";
         }
      }
      std::cout << "\n   +-----+-----+-----+-----+-----+-----+-----+-----+-----+\n";
   }
   std::cout << "\n";
   printCaptured(false);
   std::cout << "\n";
}

/*********************************************
 * PRINT CAPTURED
 * Prints the captured pieces currently owned
 * by the specified color.
**********************************************/
std::list<Piece*> Board::getCaptured(bool isWhite) {
   std::list<Piece*> captured;
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p != nullptr && p->getPosition().getRow() == 9 && p->getPosition().getCol() == 9 && p->getIsWhite() == isWhite) {
         captured.push_back(p);
      }
   }
   return captured;
}

/*********************************************
 * PRINT CAPTURED
 * Displays the captured area for either
 * isWhite or !isWhite.
 *********************************************/
void Board::printCaptured(bool isWhite) {
   if (isWhite) {
      std::cout << "Droppable by White: ";
   }
   else {
      std::cout << "Droppable by Black: ";
   }
   bool hasCaptured = false;
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p != nullptr && p->getPosition().getRow() == 9 && p->getPosition().getCol() == 9 && p->getIsWhite() == isWhite) {
         std::cout << "[" << p->getSymbol() << "] ";
         hasCaptured = true;
      }
   }
   if (!hasCaptured) {
      std::cout << "None";
   }
   std::cout << "\n";
}

/*******************************************
 * REPLACE PIECE
 * Replaces a Piece in pieces and places it 
 * in the correct position.
 ********************************************/
void Board::replacePiece(int id, Piece* newPiece) {
   if (id >= 0 && id < 40) {
      pieces[id] = newPiece;
   }
   if (newPiece != nullptr && newPiece->getPosition().isValid()) {
      board[newPiece->getPosition().getRow()][newPiece->getPosition().getCol()] = newPiece;
   }
}

/*******************************************
 * HAS PAWN IN COLUMN
 * Checks whether the given player already has
 * an unpromoted Pawn in the specified column.
 ********************************************/
bool Board::hasPawnInCol(int col, bool isWhite) const {
   if (col < 0 || col > 8) {
      return false;
   }
   for (int r = 0; r < 9; ++r) {
      Piece* p = board[r][col];
      if (p != nullptr && !p->isEmpty() && p->getIsWhite() == isWhite) {
         if (dynamic_cast<Pawn*>(p) != nullptr) {
            return true;
         }
      }
   }
   return false;
}

/*******************************************
 * GET KING POSITION
 * Gets the current board position of the
 * specified player's King.
 ********************************************/
Position Board::getKingPosition(bool isWhite) const {
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p != nullptr && p->getIsWhite() == isWhite && dynamic_cast<King*>(p) != nullptr) {
         return p->getPosition();
      }
   }
   return Position(-1, -1);
}

/*******************************************
 * IS IN CHECK
 * Determines whether the specified player's
 * King is currently being attacked by an
 * opponent piece.
 ********************************************/
bool Board::isInCheck(bool isWhite) {
   Position kingPos = getKingPosition(isWhite);
   if (!kingPos.isValid()) {
      return false;
   }
   // Check if any opponent piece on the board can attack kingPos
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p != nullptr && p->getIsWhite() != isWhite && p->getPosition().isValid()) {
         std::list<Move> opponentMoves;
         opponentMoves = p->getMoves(opponentMoves, *this);
         for (const Move& m : opponentMoves) {
            if (m.posTo.getRow() == kingPos.getRow() && m.posTo.getCol() == kingPos.getCol()) {
               return true;
            }
         }
      }
   }
   return false;
}

/*******************************************
 * DOES MOVE LEAVE KING IN CHECK
 * Simulates a candidate move or drop and
 * tests if the player's King would be in check.
 ********************************************/
bool Board::doesMoveLeaveKingInCheck(const Move& move, bool isWhite) {
   Position posFrom = move.posFrom;
   Position posTo = move.posTo;
   Piece* movingPiece = move.piece;

   if (movingPiece == nullptr || !posTo.isValid()) {
      return true;
   }

   bool inCheck = false;

   if (move.isDrop()) {
      // 1. Simulate drop
      Piece* originalTarget = board[posTo.getRow()][posTo.getCol()];
      board[posTo.getRow()][posTo.getCol()] = movingPiece;
      movingPiece->setPosition(posTo);

      inCheck = isInCheck(isWhite);

      // 2. Undo drop
      board[posTo.getRow()][posTo.getCol()] = originalTarget;
      movingPiece->setPosition(Position(9, 9));
   }
   else {
      // 1. Simulate board move
      Piece* capturedPiece = board[posTo.getRow()][posTo.getCol()];
      Empty tempEmpty;

      board[posTo.getRow()][posTo.getCol()] = movingPiece;
      board[posFrom.getRow()][posFrom.getCol()] = &tempEmpty;
      movingPiece->setPosition(posTo);
      if (capturedPiece != nullptr && !capturedPiece->isEmpty()) {
         capturedPiece->setPosition(Position(9, 9));
      }

      inCheck = isInCheck(isWhite);

      // 2. Undo board move
      board[posFrom.getRow()][posFrom.getCol()] = movingPiece;
      board[posTo.getRow()][posTo.getCol()] = capturedPiece;
      movingPiece->setPosition(posFrom);
      if (capturedPiece != nullptr && !capturedPiece->isEmpty()) {
         capturedPiece->setPosition(posTo);
      }
   }
   return inCheck;
}

/*******************************************
 * GET PSEUDO-LEGAL MOVES
 * Returns all candidate board moves and drops
 * without validating whether the King is left
 * in check.
 ********************************************/
std::list<Move> Board::getPseudoLegalMoves(bool isWhite) {
   std::list<Move> pseudoMoves;

   // Normal moves
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p->getIsWhite() == isWhite && p->getPosition().isValid()) {
         pseudoMoves = p->getMoves(pseudoMoves, *this);
      }
   }

   // Drops
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p->getIsWhite() == isWhite && p->getPosition().getRow() == 9 && p->getPosition().getCol() == 9) {
         bool isPawn = (dynamic_cast<Pawn*>(p) != nullptr);

         for (int c = 0; c < 9; ++c) {
            if (isPawn && hasPawnInCol(c, isWhite)) {
               continue;
            }

            for (int r = 0; r < 9; ++r) {
               if (board[r][c]->isEmpty()) {
                  pseudoMoves.push_back(Move(Position(9, 9), Position(r, c), p));
               }
            }
         }
      }
   }

   return pseudoMoves;
}

/*******************************************
 * GET LEGAL MOVES
 * Returns only moves that do not leave the 
 * moving player's King in check.
 ********************************************/
std::list<Move> Board::getLegalMoves(bool isWhite) {
   std::list<Move> pseudoMoves = getPseudoLegalMoves(isWhite);
   std::list<Move> legalMoves;
   for (const Move& move : pseudoMoves) {
      // Move cannot leave own King in check
      if (doesMoveLeaveKingInCheck(move, isWhite)) {
         continue;
      }
      // Uchifuzume
      if (uchifuzume(move, isWhite)) {
         continue;
      }
      legalMoves.push_back(move);
   }
   return legalMoves;
}

/*******************************************
 * IS CHECKMATE
 * Returns true if the player is currently in
 * check and has no legal moves to escape.
 ********************************************/
bool Board::isCheckmate(bool isWhite) {
   return isInCheck(isWhite) && getLegalMoves(isWhite).empty();
}

/*******************************************
 * IS STALEMATE
 * Returns true if the player is NOT in check
 * but has no legal moves available.
 ********************************************/
bool Board::isStalemate(bool isWhite) {
   return !isInCheck(isWhite) && getLegalMoves(isWhite).empty();
}

/*******************************************
 * UCHIFUZUME
 * Ensures that a player cannot drop a Pawn as
 * the checkmating move.
 ********************************************/
bool Board::uchifuzume(const Move& move, bool isWhite) {
   if (!move.isDrop()) {
      return false;
   }
   if (dynamic_cast<Pawn*>(move.piece) == nullptr) {
      return false;
   }
   Position posTo = move.posTo;
   if (!posTo.isValid()) {
      return false;
   }
   // Simulate pawn drop
   Piece* originalTarget = board[posTo.getRow()][posTo.getCol()];
   board[posTo.getRow()][posTo.getCol()] = move.piece;
   move.piece->setPosition(posTo);
   // Check for checkmate
   bool deliversCheckmate = isCheckmate(!isWhite);
   // Undo drop
   board[posTo.getRow()][posTo.getCol()] = originalTarget;
   move.piece->setPosition(Position(9, 9));
   return deliversCheckmate;
}

/*******************************************
 * GET POSITION KEY
 * Encodes the current state of the board,
 * the pieces in hand each player's hand,
 * and whose turn it is.
 ********************************************/
std::string Board::getPositionKey(bool whiteTurn) const {
   std::string key;
   key.reserve(256);

   // On Board
   for (int r = 0; r < 9; ++r) {
      for (int c = 0; c < 9; ++c) {
         Piece* p = board[r][c];
         if (p == nullptr || p->isEmpty()) {
            key += ".";
         }
         else {
            key += p->getSymbol();
         }
      }
      key += "/";
   }

   // In hand
   std::map<std::string, int> whiteHand;
   std::map<std::string, int> blackHand;
   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p != nullptr && p->getPosition().getRow() == 9 && p->getPosition().getCol() == 9) {
         if (p->getIsWhite()) {
            whiteHand[p->getSymbol()]++;
         }
         else {
            blackHand[p->getSymbol()]++;
         }
      }
   }

   key += "|W:";
   for (const auto& pair : whiteHand) {
      key += pair.first + std::to_string(pair.second) + ";";
   }
   key += "|B:";
   for (const auto& pair : blackHand) {
      key += pair.first + std::to_string(pair.second) + ";";
   }

   return key;
}

/*******************************************
 * RECORD CURRENT STATE
 * Saves the current position, and updates its
 * count.
 ********************************************/
void Board::recordCurrentState(bool whiteTurn) {
   std::string key = getPositionKey(whiteTurn);
   positionHistory.push_back(key);
   positionCounts[key]++;
}

/*******************************************
 * GET REPETITION COUNT
 * Returns how many times a position has
 * occurred in the current game.
 ********************************************/
int Board::getRepetitionCount(bool whiteTurn) const {
   std::string key = getPositionKey(whiteTurn);
   auto it = positionCounts.find(key);
   if (it != positionCounts.end()) {
      return it->second;
   }
   return 0;
}

/*******************************************
 * IS SENNICHITE
 * A game state cannot legally be repeated 4 
 * times.
 ********************************************/
bool Board::isSennichite(bool whiteTurn) const {
   return getRepetitionCount(whiteTurn) > 3;
}

/*******************************************
 * GET SIMULATED POSITION KEY
 * Constructs the key that would result from
 * executing a move.
 ********************************************/
std::string Board::getSimulatedPositionKey(const Move& move, bool isWhite) const {
   Position posFrom = move.posFrom;
   Position posTo = move.posTo;
   Piece* movingPiece = move.piece;

   if (movingPiece == nullptr || !posTo.isValid()) {
      return "";
   }

   // Determine the moving piece's symbol after the move
   std::string movingSymbol = movingPiece->getSymbol();
   Move m(posFrom, posTo, movingPiece);
   if (m.mustPromote(movingPiece)) {
      char typeLetter = movingPiece->getSymbol()[3];
      movingSymbol = std::string(" ") + (isWhite ? "W+" : "B+") + typeLetter;
   }

   // Encode the board
   std::string key;
   key.reserve(256);

   for (int r = 0; r < 9; ++r) {
      for (int c = 0; c < 9; ++c) {
         if (r == posTo.getRow() && c == posTo.getCol()) {
            key += movingSymbol;
         }
         else if (!move.isDrop() && posFrom.isValid() && r == posFrom.getRow() && c == posFrom.getCol()) {
            key += ".";
         }
         else {
            Piece* p = board[r][c];
            if (p == nullptr || p->isEmpty()) {
               key += ".";
            }
            else {
               key += p->getSymbol();
            }
         }
      }
      key += "/";
   }

   // Add pieces in hand
   std::map<std::string, int> whiteHand;
   std::map<std::string, int> blackHand;

   for (int i = 0; i < 40; ++i) {
      Piece* p = pieces[i];
      if (p != nullptr && p->getPosition().getRow() == 9 && p->getPosition().getCol() == 9) {
         if (p->getIsWhite()) {
            whiteHand[p->getSymbol()]++;
         }
         else {
            blackHand[p->getSymbol()]++;
         }
      }
   }

   if (move.isDrop()) {
      // Decrement hand counts
      if (isWhite) {
         whiteHand[movingPiece->getSymbol()]--;
         if (whiteHand[movingPiece->getSymbol()] <= 0) {
            whiteHand.erase(movingPiece->getSymbol());
         }
      }
      else {
         blackHand[movingPiece->getSymbol()]--;
         if (blackHand[movingPiece->getSymbol()] <= 0) {
            blackHand.erase(movingPiece->getSymbol());
         }
      }
   }
   else {
      // Simulate capture and demotion
      Piece* capturedPiece = board[posTo.getRow()][posTo.getCol()];
      if (capturedPiece != nullptr && !capturedPiece->isEmpty()) {
         char capLetter = capturedPiece->getSymbol()[3];
         std::string handSymbol = std::string(" ") + (isWhite ? "W " : "B ") + capLetter + " ";
         if (isWhite) {
            whiteHand[handSymbol]++;
         }
         else {
            blackHand[handSymbol]++;
         }
      }
   }

   key += "|W:";
   for (const auto& pair : whiteHand) {
      key += pair.first + std::to_string(pair.second) + ";";
   }
   key += "|B:";
   for (const auto& pair : blackHand) {
      key += pair.first + std::to_string(pair.second) + ";";
   }

   return key;
}

/*******************************************
 * GET MOVE REPETITION COUNT
 * Returns how many times the state resulting
 * from a move has already been recorded.
 ********************************************/
int Board::getMoveRepetitionCount(const Move& move, bool isWhite) const {
   std::string nextKey = getSimulatedPositionKey(move, isWhite);
   if (nextKey.empty()) {
      return 0;
   }
   auto it = positionCounts.find(nextKey);
   if (it != positionCounts.end()) {
      return it->second;
   }
   return 0;
}

/*******************************************
 * WOULD CAUSE REPETITION
 * Checks if a candidate move leads to a state
 * seen a given number of times.
 ********************************************/
bool Board::wouldCauseRepetition(const Move& move, bool isWhite, int threshold) const {
   return getMoveRepetitionCount(move, isWhite) >= threshold;
}

/*******************************************
 * CLEAR HISTORY
 * Deletes the move history after a game.
 ********************************************/
void Board::clearHistory() {
   positionHistory.clear();
   positionCounts.clear();
}

/*********************************************
 * GET MATERIAL
 * Calculates (arbitrary) piece values. These
 * values are used to reward and punish 
 * captures and trades.
 *********************************************/
double Board::getMaterial(bool isWhite) const {
   double total = 0.0;
   for (int i = 0; i < 40; ++i) {
      if (pieces[i] && pieces[i]->getIsWhite() == isWhite) {
         total += pieces[i]->getValue();
      }
   }
   return total;
}
double Board::getMaterialBalance(bool isWhite) const {
   return getMaterial(isWhite) - getMaterial(!isWhite);
}