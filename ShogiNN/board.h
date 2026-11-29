#pragma once
#include <list>
#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include "position.h"
#include "move.h"
class Piece;

class Board {
public:
   // Attributes
   Piece* board[9][9];
   Piece* pieces[40];
   std::vector<std::string> positionHistory;
   std::unordered_map<std::string, int> positionCounts;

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
   double getMaterial(bool isWhite) const;
   double getMaterialBalance(bool isWhite) const;

   // Repetition detection
   std::string getPositionKey(bool whiteTurn) const;
   std::string getSimulatedPositionKey(const Move& move, bool isWhite) const;
   void recordCurrentState(bool whiteTurn);
   int getRepetitionCount(bool whiteTurn) const;
   int getMoveRepetitionCount(const Move& move, bool isWhite) const;
   bool isSennichite(bool whiteTurn) const;
   bool wouldCauseRepetition(const Move& move, bool isWhite, int threshold = 1) const;
   void clearHistory();
};