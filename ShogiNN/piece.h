#pragma once
#include <string>
#include "position.h"
#include "move.h"
#include <list>
class Board;

/*********************************************
* PIECE
* An abstract base class for shogi pieces.
**********************************************/
class Piece {
private:
   bool isWhite;
   bool canPromote;
   bool isPromoted;
   Position pos;

   // Getters
   void slide(Position pos, Board& b, std::list<Move>& moves, int verticalSlide, int horizontalSlide) const;
protected:
   std::string symbol;
   void capture(Board& b);
public:
   // Constructors
   Piece(bool isWhite, bool isPromoted = false, Position pos = Position(-1, -1))
        : isWhite(isWhite), isPromoted(isPromoted), pos(pos) {}

   // Getters
   Position& getPosition() { return pos; }
   std::string getSymbol() const { return symbol; }
   bool getIsWhite() const { return isWhite; }
   virtual bool isEmpty() const { return false; }
   bool getCanPromote() const { return canPromote; }
   bool getIsPromoted() const { return isPromoted; }
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) = 0;

   // Setters
   virtual Piece* demote(Board& b)  { return this; }
   virtual Piece* promote(Board& b) { return this; }
   void setPosition(Position position) { pos = position; }
   bool executeMove(Move move, Board& b);
   bool executeMoveNet(Position& posTo, Board& b);
   void drop(Move drop, Board& b);
};

/*********************************************
* EMPTY
* An empty space.
**********************************************/
class Empty : public Piece {
   public:
   Empty() : Piece(false, false, Position(-1, -1)) {
      symbol = "    ";
   }
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override { return moves; }
   virtual bool isEmpty() const override { return true; }
};

/*********************************************
* TESTPIECE
* A piece used to test the neural network
* prototype.
**********************************************/
class TestPiece : public Piece {
public:
   TestPiece(bool isWhite, Position pos)
      : Piece(isWhite, false, pos)
   {
      symbol = getIsWhite() ? "test" : u8"test";
   }
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
};

/*********************************************
* KING
* The King.
**********************************************/
class King : public Piece {
public:
   King(bool isWhite, Position pos)
      : Piece(isWhite, false, pos)
   {
      symbol = getIsWhite() ? u8" 王 " : u8" 玉 ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
};