#include <iostream>
#include "testNeuron.h"
#include "testLayer.h"
#include "board.h"
#include "piece.h"
#include "prototypeNN.h"

int main()
{
   //runAllNeuronTests();
   //runAllLayerTests();

   Board board;
   PrototypeNN whiteNN;
   PrototypeNN blackNN;

   std::cout << "========================================\n";
   std::cout << "       SHOGI NN PROTOTYPE DEMO 2        \n";
   std::cout << "========================================\n";
   std::cout << "\n--- INITIAL BOARD STATE ---";
   board.printBoard();
   bool whiteTurn = true; // White starts
   const int maxMoves = 30; // Configurable move limit
   for (int moveNum = 1; moveNum <= maxMoves; ++moveNum) {
      std::string playerStr = whiteTurn ? "WHITE (P1)" : "BLACK (P2)";
      std::string opponentStr = whiteTurn ? "BLACK (P2)" : "WHITE (P1)";
      std::string netName = whiteTurn ? "White Neural Net" : "Black Neural Net";
      std::cout << "----------------------------------------\n";
      std::cout << ">>> MOVE " << moveNum << ": " << playerStr << " TO MOVE <<<\n";
      std::cout << ">>> Evaluating via " << netName << "...\n";
      std::cout << "----------------------------------------\n";
      // 1. Snapshot piece positions before move
      Position prevPositions[40];
      for (int i = 0; i < 40; ++i) {
         prevPositions[i] = board.pieces[i]->getPosition();
      }
      // 2. Select the appropriate network for the current player
      PrototypeNN& activeNN = whiteTurn ? whiteNN : blackNN;
      bool success = activeNN.process(board, whiteTurn);
      if (!success) {
         if (board.isCheckmate(whiteTurn)) {
            std::cout << "\n========================================\n";
            std::cout << ">>> CHECKMATE! " << playerStr << " has no legal moves and is in check.\n";
            std::cout << ">>> " << opponentStr << " WINS! <<<\n";
            std::cout << "========================================\n";
         }
         else if (board.isStalemate(whiteTurn)) {
            std::cout << "\n========================================\n";
            std::cout << ">>> STALEMATE! " << playerStr << " has no legal moves.\n";
            std::cout << ">>> GAME DRAWN! <<<\n";
            std::cout << "========================================\n";
         }
         else {
            std::cout << "[ERROR] No legal moves available for " << playerStr << "!\n";
         }
         break;
      }
      // 3. Identify moved and captured pieces
      int movedPieceIdx = -1;
      int capturedPieceIdx = -1;
      for (int i = 0; i < 40; ++i) {
         Position curr = board.pieces[i]->getPosition();
         Position prev = prevPositions[i];
         if (curr.getRow() != prev.getRow() || curr.getCol() != prev.getCol()) {
            if (curr.isValid()) {
               movedPieceIdx = i;
            }
            else {
               capturedPieceIdx = i; // Sent to (9, 9)
            }
         }
      }
      // 4. Report move and capture details
      if (movedPieceIdx != -1) {
         Piece* p = board.pieces[movedPieceIdx];
         Position from = prevPositions[movedPieceIdx];
         Position to = p->getPosition();
         if (!from.isValid() || (from.getRow() == 9 && from.getCol() == 9)) {
            std::cout << ">> Action (" << netName << "): Dropped Piece #" << movedPieceIdx
               << " [" << (p->getIsWhite() ? "White" : "Black") << " " << p->getSymbol() << "]"
               << " onto (" << to.getRow() << ", " << to.getCol() << ")\n";
         }
         else {
            std::cout << ">> Action (" << netName << "): Moved Piece #" << movedPieceIdx
               << " [" << (p->getIsWhite() ? "White" : "Black") << " " << p->getSymbol() << "]"
               << " from (" << from.getRow() << ", " << from.getCol() << ")"
               << " -> to (" << to.getRow() << ", " << to.getCol() << ")\n";
         }
      }
      if (capturedPieceIdx != -1) {
         Position capAt = prevPositions[capturedPieceIdx];
         std::cout << ">> Capture: Captured Piece #" << capturedPieceIdx
            << " at (" << capAt.getRow() << ", " << capAt.getCol() << ")!\n";
      }
      // 5. Display board state after the move
      std::cout << "\n--- BOARD STATE AFTER MOVE " << moveNum << " ---";
      board.printBoard();
      // 6. Check if the opponent was checkmated or stalemated by this move
      bool opponentColor = !whiteTurn;
      if (board.isCheckmate(opponentColor)) {
         std::cout << "\n========================================\n";
         std::cout << ">>> CHECKMATE! " << opponentStr << " is checkmated!\n";
         std::cout << ">>> " << playerStr << " WINS! <<<\n";
         std::cout << "========================================\n";
         break;
      }
      else if (board.isStalemate(opponentColor)) {
         std::cout << "\n========================================\n";
         std::cout << ">>> STALEMATE! " << opponentStr << " has no legal moves.\n";
         std::cout << ">>> GAME DRAWN! <<<\n";
         std::cout << "========================================\n";
         break;
      }
      else if (board.isInCheck(opponentColor)) {
         std::cout << ">> ALERT: " << opponentStr << " is in CHECK!\n";
      }
      // Switch sides
      whiteTurn = !whiteTurn;
   }
   std::cout << "========================================\n";
   std::cout << "            DEMO COMPLETE!              \n";
   std::cout << "========================================\n";
   return 0;
}