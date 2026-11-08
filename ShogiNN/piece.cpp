#include "piece.h"
#include "board.h"
#include <array>

/*********************************************
* EXECUTE MOVE
* Executes a move. Has two versions, one for
* the neural network and one human players.
**********************************************/
bool Piece::executeMoveNet(Position& posTo, Board& b) {
   // Drop
   if (!pos.isValid() || (pos.getRow() == 9 && pos.getCol() == 9)) {
      drop(Move(pos, posTo, this), b);
      return true;
   }

   // Normal move
   if (!b.board[posTo.getRow()][posTo.getCol()]->isEmpty()) {
      b.board[posTo.getRow()][posTo.getCol()]->capture(b);
   }
   Position oldPos = pos;
   b.board[posTo.getRow()][posTo.getCol()] = this;
   b.board[oldPos.getRow()][oldPos.getCol()] = new Empty();
   pos = posTo;

   Move m(oldPos, posTo, this);
   if (m.mustPromote(this)) {
      promote(b);
   }
   return true;
}

bool Piece::executeMove(Move move, Board& b) {
   Position posTo = move.posTo;
   if (!posTo.isValid()) {
      return false;
   }

   // If dropping from Position(9, 9)
   if (move.isDrop()) {
      drop(move, b);
      return true;
   }

   // Regular board move
   if (!b.board[posTo.getRow()][posTo.getCol()]->isEmpty()) {
      b.board[posTo.getRow()][posTo.getCol()]->capture(b);
   }
   Position oldPos = pos;
   b.board[posTo.getRow()][posTo.getCol()] = this;
   b.board[oldPos.getRow()][oldPos.getCol()] = new Empty();
   pos = posTo;

   if (move.mustPromote(this)) {
      promote(b);
   }
   return true;
}


/*********************************************
* DROP
* Executes a drop (a move from (9, 9)).
***********************************************/
void Piece::drop(Move drop, Board& b) {
   Position target = drop.posTo;
   if (!target.isValid() || !b.board[target.getRow()][target.getCol()]->isEmpty()) {
      return;
   }
   // Nifu check for Pawns
   if (dynamic_cast<Pawn*>(this) != nullptr && b.hasPawnInCol(target.getCol(), getIsWhite())) {
      return;
   }
   // Uchifuzume check for Pawns
   if (dynamic_cast<Pawn*>(this) != nullptr && b.uchifuzume(drop, getIsWhite())) {
      return;
   }
   b.board[target.getRow()][target.getCol()] = this;
   pos = target;
}

/*********************************************
* CAPTURE
* Allows a piece to be captured.
**********************************************/
void Piece::capture(Board& b) {
   isWhite = !isWhite;
   pos = Position(9, 9);

   // If I implement a GUI, I'll need to rotate the pieces instead.
   if (symbol.length() >= 2) {
      if (symbol[1] == 'W') symbol[1] = 'B';
      else if (symbol[1] == 'B') symbol[1] = 'W';
   }
   demote(b);
}


/********************************************
*********************************************
* PIECE MOVEMENT METHODS
**********************************************
**********************************************/


/*********************************************
* SLIDE
* Allows a piece to move by sliding.
**********************************************/
void Piece::slide(Position pos, Board& b, std::list<Move>& moves, int verticalSlide, int horizontalSlide) const {
   int row = pos.getRow();
   int col = pos.getCol();
   while (true) {
      row += verticalSlide;
      col += horizontalSlide;
      Position newPos(row, col);
      if (!newPos.isValid()) break;
      if (b.board[row][col]->isEmpty()) {
         moves.push_back(Move(pos, newPos, const_cast<Piece*>(this)));
      }
      else if (b.board[row][col]->getIsWhite() != getIsWhite()) {
         moves.push_back(Move(pos, newPos, const_cast<Piece*>(this)));
         break; // Can't slide past an opponent's piece
      }
      else {
         break; // Can't slide past your own piece
      }
   }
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
* UNPROMOTED PIECES
**********************************************/

/*********************************************
* KING
* The King.
***********************************************/
std::list<Move> King::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   int adj[8][2] = {{-1, -1}, {-1, 0}, {-1, 1},
                    {0, -1},           {0, 1},
                    {1, -1},  {1, 0},  {1, 1}};
   for (int a = 0; a < 8; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* GOLD
* The Gold General.
***********************************************/
std::list<Move> Gold::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 6> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 6>{{
         {-1, -1}, {-1, 0 }, {-1, 1 },
         { 0, -1},           { 0, 1 },
                   { 1, 0 }
      }}
      : std::array<std::array<int, 2>, 6>{{
                   {-1, 0 },
         { 0, -1},           { 0, 1 },
         { 1, -1}, { 1, 0 }, { 1, 1 }
      }};
   for (int a = 0; a < 6; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* SILVER
* The Silver General.
***********************************************/
std::list<Move> Silver::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 5> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 5>{{
         {-1, -1}, {-1, 0 }, {-1, 1 },

         { 1, -1},           { 1, 1 }
      }}
      : std::array<std::array<int, 2>, 5>{{
         {-1, -1},           {-1, 1 },
         
         { 1, -1}, { 1, 0 }, { 1, 1 }
      }};
   for (int a = 0; a < 5; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* KNIGHT
* The Knight.
***********************************************/
std::list<Move> Knight::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 2> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 2>{{
         {-2, -1}, {-2, 1 }
         }}
      : std::array<std::array<int, 2>, 2>{ {
         { 2, -1}, { 2, 1 }
      }};
   for (int a = 0; a < 2; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* LANCE
* The Lance.
***********************************************/
std::list<Move> Lance::getMoves(std::list<Move> moves, Board& b)
{
   if (getIsWhite()) {
      slide(getPosition(), b, moves, -1, 0); // Slide up
   }
   else {
      slide(getPosition(), b, moves, 1, 0); // Slide down
   }
   return moves;
}

/*********************************************
* BISHOP
* The Bishop.
***********************************************/
std::list<Move> Bishop::getMoves(std::list<Move> moves, Board& b)
{
   slide(getPosition(), b, moves, -1, -1);
   slide(getPosition(), b, moves, -1,  1);
   slide(getPosition(), b, moves,  1, -1);
   slide(getPosition(), b, moves,  1,  1);
   return moves;
}

/*********************************************
* ROOK
* The Rook.
***********************************************/
std::list<Move> Rook::getMoves(std::list<Move> moves, Board& b)
{
   slide(getPosition(), b, moves, -1,  0);
   slide(getPosition(), b, moves,  1,  0);
   slide(getPosition(), b, moves,  0, -1);
   slide(getPosition(), b, moves,  0,  1);
   return moves;
}

/*********************************************
* PAWN
* The Pawn.
***********************************************/
std::list<Move> Pawn::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   if (getIsWhite()) {
      Position newPos(row + 1, col);
      if (newPos.isValid() && ((b.board[newPos.getRow()][newPos.getCol()]->isEmpty())
         || !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   else {
      Position newPos(row - 1, col);
      if (newPos.isValid() && ((b.board[newPos.getRow()][newPos.getCol()]->isEmpty())
         || b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* PROMOTED PIECES
**********************************************/

/*********************************************
* PROMOTED SILVER
* The Promoted Silver General.
***********************************************/
std::list<Move> PromotedSilver::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 6> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 6>{{
         {-1, -1}, {-1, 0 }, {-1, 1 },
         { 0, -1},           { 0, 1 },
                   { 1, 0 }
      }}
      : std::array<std::array<int, 2>, 6>{{
                   {-1, 0 },
         { 0, -1},           { 0, 1 },
         { 1, -1}, { 1, 0 }, { 1, 1 }
      }};
   for (int a = 0; a < 6; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* PROMOTED KNIGHT
* The Promoted Knight.
***********************************************/
std::list<Move> PromotedKnight::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 6> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 6>{{
         {-1, -1}, {-1, 0 }, {-1, 1 },
         { 0, -1},           { 0, 1 },
                   { 1, 0 }
      }}
      : std::array<std::array<int, 2>, 6>{{
                   {-1, 0 },
         { 0, -1},           { 0, 1 },
         { 1, -1}, { 1, 0 }, { 1, 1 }
      }};
   for (int a = 0; a < 6; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* PROMOTED LANCE
* The Promoted Lance.
***********************************************/
std::list<Move> PromotedLance::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 6> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 6>{{
         {-1, -1}, {-1, 0 }, {-1, 1 },
         { 0, -1},           { 0, 1 },
                   { 1, 0 }
      }}
      : std::array<std::array<int, 2>, 6>{{
                   {-1, 0 },
         { 0, -1},           { 0, 1 },
         { 1, -1}, { 1, 0 }, { 1, 1 }
      }};
   for (int a = 0; a < 6; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/*********************************************
* HORSE
* The Promoted Bishop.
***********************************************/
std::list<Move> Horse::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   int adj[4][2] = {          {-1, 0 },
                    { 0, -1},           { 0, 1 },
                              { 1, 0 }};
   for (int a = 0; a < 4; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   slide(getPosition(), b, moves, -1, -1);
   slide(getPosition(), b, moves, -1, 1);
   slide(getPosition(), b, moves, 1, -1);
   slide(getPosition(), b, moves, 1, 1);
   return moves;
}

/*********************************************
* DRAGON
* The Promoted Rook.
***********************************************/
std::list<Move> Dragon::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   int adj[4][2] = {{-1, -1},           {-1, 1 },

                    { 1, -1},           { 1, 1 }};
   for (int a = 0; a < 4; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   slide(getPosition(), b, moves, -1, 0);
   slide(getPosition(), b, moves, 1, 0);
   slide(getPosition(), b, moves, 0, -1);
   slide(getPosition(), b, moves, 0, 1);
   return moves;
}

/*********************************************
* TOKIN
* The Promoted Pawn.
***********************************************/
std::list<Move> Tokin::getMoves(std::list<Move> moves, Board& b)
{
   int row = getPosition().getRow();
   int col = getPosition().getCol();
   std::array<std::array<int, 2>, 6> adj =
      getIsWhite()
      ? std::array<std::array<int, 2>, 6>{{
         {-1, -1}, {-1, 0 }, {-1, 1 },
         { 0, -1},           { 0, 1 },
                   { 1, 0 }
      }}
      : std::array<std::array<int, 2>, 6>{{
                   {-1, 0 },
         { 0, -1},           { 0, 1 },
         { 1, -1}, { 1, 0 }, { 1, 1 }
      }};
   for (int a = 0; a < 6; ++a) {
      Position newPos(row + adj[a][0], col + adj[a][1]);
      if (newPos.isValid() && ((getIsWhite() ? !b.board[newPos.getRow()][newPos.getCol()]->getIsWhite()
         : b.board[newPos.getRow()][newPos.getCol()]->getIsWhite())
         || b.board[newPos.getRow()][newPos.getCol()]->isEmpty())) {
         moves.push_back(Move(getPosition(), newPos, this));
      }
   }
   return moves;
}

/********************************************
*********************************************
* PIECE PROMOTION METHODS
**********************************************
**********************************************/

/*********************************************
* SILVER
* The Silver General becomes a Promoted Silver
* (Narigin).
***********************************************/
Piece* Silver::promote(Board& b) {
   Piece* newPiece = new PromotedSilver(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* KNIGHT
* The Knight becomes a Promoted Knight
* (Narikei).
***********************************************/
Piece* Knight::promote(Board& b) {
   Piece* newPiece = new PromotedKnight(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* LANCE
* The Lance becomes a Promoted Lance (Narikyo).
**********************************************/
Piece* Lance::promote(Board& b) {
   Piece* newPiece = new PromotedLance(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* BISHOP
* The Bishop becomes a Horse (Ryuma).
***********************************************/
Piece* Bishop::promote(Board& b) {
   Piece* newPiece = new Horse(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* ROOK
* The Rook becomes a Dragon (Ryuo).
***********************************************/
Piece* Rook::promote(Board& b) {
   Piece* newPiece = new Dragon(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* PAWN
* The Pawn becomes a Tokin.
**********************************************/
Piece* Pawn::promote(Board& b) {
   Piece* newPiece = new Tokin(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/********************************************
*********************************************
* PIECE DEMOTION METHODS
**********************************************
**********************************************/

/*********************************************
* PROMOTED SILVER
* The Promoted Silver (Narigin) becomes a
* Silver General.
***********************************************/
Piece* PromotedSilver::demote(Board& b) {
   Piece* newPiece = new Silver(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* PROMOTED KNIGHT
* The Promoted Knight (Narikei) becomes a
* Knight.
***********************************************/
Piece* PromotedKnight::demote(Board& b) {
   Piece* newPiece = new Knight(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* PROMOTED LANCE
* The Promoted Lance (Narikyo) becomes a Lance.
***********************************************/
Piece* PromotedLance::demote(Board& b) {
   Piece* newPiece = new Lance(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* HORSE
* The Horse (Ryuma) becomes a Bishop.
***********************************************/
Piece* Horse::demote(Board& b) {
   Piece* newPiece = new Bishop(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* DRAGON
* The Dragon (Ryuo) becomes a Rook.
***********************************************/
Piece* Dragon::demote(Board& b) {
   Piece* newPiece = new Rook(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}

/*********************************************
* TOKIN
* The Tokin (Promoted Pawn) becomes a Pawn.
***********************************************/
Piece* Tokin::demote(Board& b) {
   Piece* newPiece = new Pawn(getIsWhite(), getPosition(), getId());
   b.replacePiece(getId(), newPiece);
   delete this;
   return newPiece;
}