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
   PrototypeNN nn;
   std::cout << "========================================\n";
   std::cout << "        SHOGINN 3-MOVE PROTOTYPE DEMO   \n";
   std::cout << "========================================\n";
   std::cout << "\n--- INITIAL BOARD STATE ---";
   board.printBoard();
   bool whiteTurn = true; // White starts
   for (int moveNum = 1; moveNum <= 3; ++moveNum) {
      std::string playerStr = whiteTurn ? "WHITE (P1)" : "BLACK (P2)";
      std::cout << "----------------------------------------\n";
      std::cout << ">>> MOVE " << moveNum << ": " << playerStr << " TO MOVE <<<\n";
      std::cout << "----------------------------------------\n";
      // 1. Snapshot piece positions before the move
      Position prevPositions[40];
      for (int i = 0; i < 40; ++i) {
         prevPositions[i] = board.pieces[i]->getPosition();
      }
      // 2. Neural Net chooses and executes the move via masking
      bool success = nn.process(board, whiteTurn);
      if (!success) {
         std::cout << "[ERROR] No legal moves available for " << playerStr << "!\n";
         break;
      }
      // 3. Catch which piece moved and if any piece was captured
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
      // 4. Report the move details
      if (movedPieceIdx != -1) {
         Piece* p = board.pieces[movedPieceIdx];
         Position from = prevPositions[movedPieceIdx];
         Position to = p->getPosition();
         std::cout << ">> Action: Moved Piece #" << movedPieceIdx
            << " [" << (p->getIsWhite() ? "White" : "Black") << " " << p->getSymbol() << "]"
            << " from (" << from.getRow() << ", " << from.getCol() << ")"
            << " -> to (" << to.getRow() << ", " << to.getCol() << ")\n";
      }
      if (capturedPieceIdx != -1) {
         Piece* cap = board.pieces[capturedPieceIdx];
         Position capAt = prevPositions[capturedPieceIdx];
         std::cout << ">> Capture: Captured Piece #" << capturedPieceIdx
            << " at (" << capAt.getRow() << ", " << capAt.getCol() << ")!\n";
      }
      // 5. Display board state after the move
      std::cout << "\n--- BOARD STATE AFTER MOVE " << moveNum << " ---";
      board.printBoard();
      // Switch sides
      whiteTurn = !whiteTurn;
   }
   std::cout << "========================================\n";
   std::cout << "            DEMO COMPLETE!              \n";
   std::cout << "========================================\n";
   return 0;
}