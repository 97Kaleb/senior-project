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
   int id;
   bool isWhite;
   bool canPromote;
   bool isPromoted;
   Position pos;
protected:
   std::string symbol;
   void capture(Board& b);
   void slide(Position pos, Board& b, std::list<Move>& moves, int verticalSlide, int horizontalSlide) const;
public:
   // Constructors
   Piece(bool isWhite, bool isPromoted = false, Position pos = Position(-1, -1), bool canPromote = false, int id = -1)
      : isWhite(isWhite), canPromote(canPromote), isPromoted(isPromoted), pos(pos), id(id) {}

   // Destructor
   virtual ~Piece() = default;

   // Getters
   int getId() const       { return id;  }
   Position& getPosition() { return pos; }
   std::string getSymbol() const { return symbol;  }
   bool getIsWhite()       const { return isWhite; }
   virtual bool isEmpty()  const   { return false; }
   bool getCanPromote() const { return canPromote; }
   bool getIsPromoted() const { return isPromoted; }
   virtual double getValue() const   { return 0.0; }
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) = 0;

   // Setters
   void setId(int newId)            { id = newId;  }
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
      symbol = getIsWhite() ? "test " : u8"test ";
   }
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
};

/*********************************************
* UNPROMOTED PIECES
**********************************************/

/*********************************************
* KING
* The King.
**********************************************/
class King : public Piece {
public:
   King(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, id)
   {
      // symbol = getIsWhite() ? u8"王将" : u8"玉将";
      symbol = getIsWhite() ? " W K " : " B K ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
};

/*********************************************
* GOLD
* The Gold General.
**********************************************/
class Gold : public Piece {
public:
   Gold(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, id)
   {
      // symbol = u8"金将";
      symbol = getIsWhite() ? " W G " : " B G ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual double getValue() const override { return 6.0; }
};

/*********************************************
* SILVER
* The Silver General.
**********************************************/
class Silver : public Piece {
public:
   Silver(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, true, id)
   {
      // symbol = u8"銀将";
      symbol = getIsWhite() ? " W S " : " B S ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* promote(Board& b) override;
   virtual double getValue() const override { return 5.0; }
};

/*********************************************
* KNIGHT
* The Knight.
**********************************************/
class Knight : public Piece {
public:
   Knight(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, true, id)
   {
      // symbol = u8"桂馬";
      symbol = getIsWhite() ? " W N " : " B N ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* promote(Board& b) override;
   virtual double getValue() const override { return 4.0; }
};

/*********************************************
* LANCE
* The Lance.
**********************************************/
class Lance : public Piece {
public:
   Lance(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, true, id)
   {
      // symbol = u8"香車";
      symbol = getIsWhite() ? " W L " : " B L ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* promote(Board& b) override;
   virtual double getValue() const override { return 3.5; }
};

/*********************************************
* BISHOP
* The Bishop.
**********************************************/
class Bishop : public Piece {
public:
   Bishop(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, true, id)
   {
      // symbol = u8"角行";
      symbol = getIsWhite() ? " W B " : " B B ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* promote(Board& b) override;
   virtual double getValue() const override { return 8.0; }
};

/*********************************************
* ROOK
* The Rook.
**********************************************/
class Rook : public Piece {
public:
   Rook(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, true, id)
   {
      // symbol = u8"飛車";
      symbol = getIsWhite() ? " W R " : " B R ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* promote(Board& b) override;
   virtual double getValue() const override { return 10.0; }
};

/*********************************************
* PAWN
* The Pawn.
**********************************************/
class Pawn : public Piece {
public:
   Pawn(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, false, pos, true, id)
   {
      // symbol = u8"歩兵";
      symbol = getIsWhite() ? " W P " : " B P ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* promote(Board& b) override;
   virtual double getValue() const override { return 1.0; }
};

/*********************************************
* PROMOTED PIECES
**********************************************/

/*********************************************
* PROMOTED SILVER
* The Promoted Silver General.
**********************************************/
class PromotedSilver : public Piece {
public:
   PromotedSilver(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, true, pos, id)
   {
      // symbol = u8"成銀";
      symbol = getIsWhite() ? " W+S " : " B+S ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* demote(Board& b) override;
   virtual double getValue() const override { return 5.5; }
};

/*********************************************
* PROMOTED KNIGHT
* The Promoted Knight.
**********************************************/
class PromotedKnight : public Piece {
public:
   PromotedKnight(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, true, pos, id)
   {
      // symbol = u8"成桂";
      symbol = getIsWhite() ? " W+N " : " B+N ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* demote(Board& b) override;
   virtual double getValue() const override { return 5.0; }
};

/*********************************************
* PROMOTED LANCE
* The Promoted Lance.
**********************************************/
class PromotedLance : public Piece {
public:
   PromotedLance(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, true, pos, id)
   {
      // symbol = u8"成香";
      symbol = getIsWhite() ? " W+L " : " B+L ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* demote(Board& b) override;
   virtual double getValue() const override { return 5.0; }
};

/*********************************************
* HORSE
* The Promoted Bishop.
**********************************************/
class Horse : public Piece {
public:
   Horse(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, true, pos, id)
   {
      // symbol = u8"龍馬";
      symbol = getIsWhite() ? " W+B " : " B+B ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* demote(Board& b) override;
   virtual double getValue() const override { return 10.0; }
};

/*********************************************
* DRAGON
* The Promoted Rook.
**********************************************/
class Dragon : public Piece {
public:
   Dragon(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, true, pos, id)
   {
      // symbol = u8"龍王';
      symbol = getIsWhite() ? " W+R " : " B+R ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* demote(Board& b) override;
   virtual double getValue() const override { return 12.0; }
};

/*********************************************
* TOKIN
* The Promoted Pawn.
**********************************************/
class Tokin : public Piece {
public:
   Tokin(bool isWhite, Position pos, int id = -1)
      : Piece(isWhite, true, pos, id)
   {
      // symbol = u8"と金";
      symbol = getIsWhite() ? " W+P " : " B+P ";
   }
   // Getters
   virtual std::list<Move> getMoves(std::list<Move> moves, Board& b) override;
   virtual Piece* demote(Board& b) override;
   virtual double getValue() const override { return 4.5; }
};