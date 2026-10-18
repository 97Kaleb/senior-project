#pragma once

/*******************************************
* POSITION
* A single position on the board.
*********************************************/
class Position {
private:
   int r;
   int c;

public:
   // Constructors
   Position() : r(0), c(0) {}
   Position(int row, int col) : r(row), c(col) {}

   // Getters
   bool isValid()   const { return (r >= 0 && r <= 8 && c >= 0 && c <= 8); }
   bool isInvalid() const { return !isValid(); }
   int  getRow() const { return r; }
   int  getCol() const { return c; }

   // Setters
   void setValid()      { r = 0; c = 0; }
   void setInvalid()    { r = 9; c = 9; }
   void setRow(int row) { r = row; }
   void setCol(int col) { c = col; }
   void set(int row, int col) { r = row; c = col; }
   void adjustRow(int delta)  { r += delta; }
   void adjustCol(int delta)  { c += delta; }
};