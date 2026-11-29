#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include "board.h"
#include "piece.h"
#include "prototypeNN.h"
#include <conio.h>

struct TrainingStep {
   std::vector<double> boardInputs;
   int pieceIndex;
   int targetRow;
   int targetCol;
   bool isWhite;
   double stepReward;
};

struct GameOutcome {
   int winner;
   int totalMoves;
   std::string reason;
   std::vector<TrainingStep> trajectory;
};

/************************************************************
 * PLAY GAME
 * Simulates a single game between two networks (or self-play).
 * If print == true, prints the ASCII board and move details.
 ************************************************************/
GameOutcome playGame(PrototypeNN& whiteNN, PrototypeNN& blackNN, bool print = false, double epsilon = 0.0, int maxMoves = 3000) {
   Board board;
   GameOutcome outcome;
   outcome.winner = 0;
   outcome.totalMoves = 0;
   outcome.reason = "Max moves reached";

   bool whiteTurn = true;
   board.recordCurrentState(whiteTurn);

   if (print) {
      std::cout << "\n========================================\n";
      std::cout << "          SHOGI MATCH STARTED           \n";
      std::cout << "========================================\n";
      board.printBoard();
   }

   for (int moveNum = 1; moveNum <= maxMoves; ++moveNum) {
      outcome.totalMoves = moveNum;
      std::string playerStr = whiteTurn ? "WHITE (P1)" : "BLACK (P2)";
      std::string opponentStr = whiteTurn ? "BLACK (P2)" : "WHITE (P1)";
      std::string netName = whiteTurn ? "White Net" : "Black Net";

      // Record boardstate before moving
      std::vector<double> inputs = PrototypeNN::encodeBoard(board);
      Position prevPositions[40];
      for (int i = 0; i < 40; ++i) {
         prevPositions[i] = board.pieces[i]->getPosition();
      }
      double matBefore = board.getMaterialBalance(whiteTurn);

      // Select and execute move
      PrototypeNN& activeNN = whiteTurn ? whiteNN : blackNN;
      bool success = activeNN.process(board, whiteTurn, epsilon);

      if (!success) {
         if (board.isCheckmate(whiteTurn)) {
            outcome.winner = whiteTurn ? -1 : 1;
            outcome.reason = playerStr + " in checkmate";
            if (print) std::cout << "\n>>> CHECKMATE! " << opponentStr << " WINS! <<<\n";
         }
         else {
            outcome.winner = 0;
            outcome.reason = playerStr + " has no legal moves (Stalemate)";
            if (print) std::cout << "\n>>> STALEMATE! Game drawn. <<<\n";
         }
         break;
      }

      // Identify moved piece
      int movedIdx = -1;
      for (int i = 0; i < 40; ++i) {
         Position curr = board.pieces[i]->getPosition();
         Position prev = prevPositions[i];
         if (curr.getRow() != prev.getRow() || curr.getCol() != prev.getCol()) {
            if (curr.isValid()) {
               movedIdx = i;
               break;
            }
         }
      }

      if (movedIdx != -1) {
         Piece* p = board.pieces[movedIdx];
         Position to = p->getPosition();
         double matAfter = board.getMaterialBalance(whiteTurn);
         double stepReward = matAfter - matBefore;
         outcome.trajectory.push_back({ inputs, movedIdx, to.getRow(), to.getCol(), whiteTurn, stepReward });

         if (print) {
            Position from = prevPositions[movedIdx];
            std::cout << "Move " << moveNum << " (" << playerStr << "): Piece #" << movedIdx
               << " [" << p->getSymbol() << "] ";
            if (!from.isValid() || (from.getRow() == 9 && from.getCol() == 9)) {
               std::cout << "Dropped onto (" << to.getRow() << ", " << to.getCol() << ")\n";
            }
            else {
               std::cout << "(" << from.getRow() << ", " << from.getCol() << ") -> ("
                  << to.getRow() << ", " << to.getCol() << ")\n";
            }
         }
      }

      if (print) {
         board.printBoard();
      }

      // Check for check-/stale-mate against opponent
      bool opponentColor = !whiteTurn;
      if (board.isCheckmate(opponentColor)) {
         outcome.winner = whiteTurn ? 1 : -1;
         outcome.reason = opponentStr + " checkmated";
         if (print) std::cout << "\n>>> CHECKMATE! " << playerStr << " WINS! <<<\n";
         break;
      }
      else if (board.isStalemate(opponentColor)) {
         outcome.winner = 0;
         outcome.reason = opponentStr + " stalemated";
         if (print) std::cout << "\n>>> STALEMATE! Game drawn. <<<\n";
         break;
      }

      // Check for repetition
      board.recordCurrentState(opponentColor);
      if (board.isSennichite(opponentColor)) {
         outcome.winner = 0;
         outcome.reason = "Repetition";
         if (print) std::cout << "\n>>> SENNICHITE! Game drawn by repetition. <<<\n";
         break;
      }

      whiteTurn = !whiteTurn;
   }

   return outcome;
}

/************************************************************
 * TRAIN SELF-PLAY
 * Runs multiple self-play games and backpropagates rewards.
 ************************************************************/
void trainSelfPlay(PrototypeNN& nn, int numGames = 20, double learningRate = 0.02, double epsilon = 0.12) {
   std::cout << "\n========================================\n";
   std::cout << "                TRAINING\n";
   std::cout << "========================================\n";
   std::cout << "Training for " << numGames << " games (LR: " << learningRate
             << ", Exploration: " << (epsilon * 100) << "%)...\n\n";

   int whiteWins = 0;
   int blackWins = 0;
   int draws = 0;
   const double gamma = 0.98;

   for (int g = 1; g <= numGames; ++g) {
      if (_kbhit()) {
         int key = _getch();
         if (key == 'q' || key == 'Q') {
            std::cout << "\n[INTERRUPT] Exit requested by user. Training stopped.\n";
            numGames = g - 1;
            break;
         }
      }
      GameOutcome result = playGame(nn, nn, false, epsilon, 3000);

      if (result.winner == 1) ++whiteWins;
      else if (result.winner == -1) ++blackWins;
      else ++draws;

      // Credit assignment & backpropagation (trained on every game including draws!)
      if (!result.trajectory.empty()) {
         size_t T = result.trajectory.size();
         for (size_t t = 0; t < T; ++t) {
            const auto& step = result.trajectory[t];

            double terminalR = 0.0;
            if (result.winner != 0) {
               terminalR = (result.winner == 1) ? (step.isWhite ? 40.0 : -40.0)
                  : (step.isWhite ? -40.0 : 40.0);
            }

            double G_t = step.stepReward + terminalR * std::pow(gamma, static_cast<double>(T - 1 - t));
            if (std::abs(G_t) < 1e-4) continue;
            std::vector<double> currentOut = nn.forward(step.boardInputs);
            double advantage = std::max(-1.0, std::min(1.0, G_t / 10.0));
            std::vector<double> output_errors(currentOut.size(), 0.0);

            output_errors[step.pieceIndex] -= advantage * (1.0 - currentOut[step.pieceIndex]);
            output_errors[40 + step.targetRow] -= advantage * (1.0 - currentOut[40 + step.targetRow]);
            output_errors[49 + step.targetCol] -= advantage * (1.0 - currentOut[49 + step.targetCol]);

            nn.backpropagate(output_errors, learningRate);
         }
      }

      std::cout << "Game " << g << "/" << numGames << ": "
         << (result.winner == 1 ? "White Won" : (result.winner == -1 ? "Black Won" : "Draw"))
         << " in " << result.totalMoves << " moves (" << result.reason << ").\n";
   }

   std::cout << "\n----------------------------------------\n";
   std::cout << "Training Complete! Summary:\n";
   std::cout << "White Wins: " << whiteWins << " | Black Wins: " << blackWins
             << " | Draws: " << draws << "\n";
   std::cout << "----------------------------------------\n";
}

/************************************************************
 * PLAY USER VS NET
 * Allows a human player to play against the neural network.
 ************************************************************/
void playUserVsNet(PrototypeNN& nn) {
   Board board;
   std::cout << "\n========================================\n"
      << "           USER VS NEURAL NET           \n"
      << "========================================\n";

   std::cout << "Choose your side:\n"
      << " 1. White (P1 - Moves first)\n"
      << " 2. Black (P2 - Moves second)\n"
      << " Choice (1/2): ";
   int sideChoice = 1;
   std::cin >> sideChoice;
   bool userIsWhite = (sideChoice == 1);

   bool whiteTurn = true;
   board.recordCurrentState(whiteTurn);

   std::vector<TrainingStep> trajectory;
   int winner = 0;
   std::string reason = "Game finished";

   for (int moveNum = 1; moveNum <= 1000; ++moveNum) {
      bool isUserTurn = (whiteTurn == userIsWhite);
      std::string playerStr = whiteTurn ? "WHITE (P1)" : "BLACK (P2)";
      std::string roleStr = isUserTurn ? "[YOU]" : "[AI]";

      std::cout << "\n----------------------------------------\n"
         << " Move " << moveNum << " - " << playerStr << " " << roleStr << "\n"
         << "----------------------------------------\n";
      board.printBoard();

      // Check for stalemate and checkmate
      std::list<Move> legalMoves = board.getLegalMoves(whiteTurn);
      if (legalMoves.empty()) {
         if (board.isCheckmate(whiteTurn)) {
            winner = whiteTurn ? -1 : 1;
            reason = playerStr + " is in checkmate";
            std::cout << "\n>>> CHECKMATE! " << (winner == (userIsWhite ? 1 : -1) ? "YOU WIN!" : "AI WINS!") << " <<<\n";
         }
         else {
            winner = 0;
            reason = "Stalemate";
            std::cout << "\n>>> STALEMATE! Game drawn. <<<\n";
         }
         break;
      }

      // Record boardstate before move
      std::vector<double> inputs = PrototypeNN::encodeBoard(board);
      Position prevPositions[40];
      for (int i = 0; i < 40; ++i) {
         prevPositions[i] = board.pieces[i]->getPosition();
      }
      double matBefore = board.getMaterialBalance(whiteTurn);

      if (isUserTurn) {
         // user's turn
         bool moveValid = false;
         while (!moveValid) {
            std::cout << "\nEnter move:\n"
               << " • Format: 'fromRow fromCol toRow toCol' (e.g., '6 4 5 4')\n"
               << " • Type 'd' to drop a captured piece\n"
               << " • Type 'moves' to show all legal moves\n"
               << " • Type 'q' to forfeit\n"
               << " >> ";
            std::string cmd;
            if (!(std::cin >> cmd)) return;

            if (cmd == "q" || cmd == "Q") {
               std::cout << "\nYou resigned the match.\n";
               winner = userIsWhite ? -1 : 1;
               reason = "User forfeited";
               break;
            }
            else if (cmd == "moves" || cmd == "m") {
               std::cout << "\nAvailable Legal Moves (" << legalMoves.size() << " total):\n";
               int count = 0;
               for (const auto& m : legalMoves) {
                  std::cout << " [" << m.piece->getSymbol() << "] ";
                  if (m.isDrop()) {
                     std::cout << "Drop -> (" << m.posTo.getRow() << ", " << m.posTo.getCol() << ")  ";
                  }
                  else {
                     std::cout << "(" << m.posFrom.getRow() << ", " << m.posFrom.getCol() << ") -> ("
                        << m.posTo.getRow() << ", " << m.posTo.getCol() << ")  ";
                  }
                  if (++count % 3 == 0) std::cout << "\n";
               }
               std::cout << "\n";
               continue;
            }
            else if (cmd == "d" || cmd == "drop") {
               std::list<Piece*> captured = board.getCaptured(userIsWhite);
               if (captured.empty()) {
                  std::cout << "[ERROR] You have no captured pieces to drop.\n";
                  continue;
               }
               std::vector<Piece*> capList(captured.begin(), captured.end());
               std::cout << "\nSelect captured piece to drop:\n";
               for (size_t i = 0; i < capList.size(); ++i) {
                  std::cout << " " << i << ". [" << capList[i]->getSymbol() << "]\n";
               }
               std::cout << "Enter piece id and target position (toRow toCol): ";
               size_t idx;
               int tr, tc;
               if (std::cin >> idx >> tr >> tc && idx < capList.size()) {
                  Piece* p = capList[idx];
                  Move tryMove(Position(9, 9), Position(tr, tc), p);

                  // Validate move legality
                  bool isLegal = false;
                  for (const auto& lm : legalMoves) {
                     if (lm.piece == p && lm.posTo.getRow() == tr && lm.posTo.getCol() == tc) {
                        isLegal = true;
                        break;
                     }
                  }
                  if (isLegal) {
                     p->executeMoveNet(tryMove.posTo, board);
                     moveValid = true;
                  }
                  else {
                     std::cout << "[ERROR] Illegal drop target.\n";
                  }
               }
            }
            else {
               try {
                  int fr = std::stoi(cmd);
                  int fc, tr, tc;
                  if (std::cin >> fc >> tr >> tc) {
                     Piece* p = board.board[fr][fc];
                     if (p->isEmpty() || p->getIsWhite() != userIsWhite) {
                        std::cout << "[ERROR] Square (" << fr << ", " << fc << ") does not contain your piece.\n";
                        continue;
                     }
                     // Check legality
                     Move tryMove(Position(fr, fc), Position(tr, tc), p);
                     bool isLegal = false;
                     for (const auto& lm : legalMoves) {
                        if (lm.piece == p && lm.posTo.getRow() == tr && lm.posTo.getCol() == tc) {
                           isLegal = true;
                           break;
                        }
                     }
                     if (!isLegal) {
                        std::cout << "[ERROR] That move is illegal.\n";
                        continue;
                     }

                     p->executeMoveNet(tryMove.posTo, board);

                     // Ask for optional promotion
                     if (tryMove.canPromote(p) && !tryMove.mustPromote(p)) {
                        std::cout << "Promote piece? (y/n): ";
                        char promChoice;
                        std::cin >> promChoice;
                        if (promChoice == 'y' || promChoice == 'Y') {
                           p->promote(board);
                        }
                     }
                     moveValid = true;
                  }
               }
               catch (...) {
                  std::cout << "[ERROR] Invalid input format.\n";
                  std::cin.clear();
                  std::cin.ignore(10000, '\n');
               }
            }
         }
         if (winner != 0) break;
      }
      else {
         // Network turn
         std::cout << "Thinking...\n";
         bool success = nn.process(board, whiteTurn, 0.0);
         if (!success) {
            std::cout << "Network has no moves available!\n";
            break;
         }
      }

      int movedIdx = -1;
      for (int i = 0; i < 40; ++i) {
         Position curr = board.pieces[i]->getPosition();
         Position prev = prevPositions[i];
         if (curr.getRow() != prev.getRow() || curr.getCol() != prev.getCol()) {
            if (curr.isValid()) {
               movedIdx = i;
               break;
            }
         }
      }

      if (movedIdx != -1) {
         Piece* p = board.pieces[movedIdx];
         Position to = p->getPosition();
         double matAfter = board.getMaterialBalance(whiteTurn);
         double stepReward = matAfter - matBefore;
         trajectory.push_back({ inputs, movedIdx, to.getRow(), to.getCol(), whiteTurn, stepReward });
      }

      bool opponentColor = !whiteTurn;
      if (board.isCheckmate(opponentColor)) {
         winner = whiteTurn ? 1 : -1;
         reason = (opponentColor == userIsWhite ? "You were checkmated" : "Network was checkmated");
         std::cout << "\n>>> CHECKMATE! " << (winner == (userIsWhite ? 1 : -1) ? "YOU WIN!" : "NETWORK WINS!") << " <<<\n";
         break;
      }
      board.recordCurrentState(opponentColor);
      if (board.isSennichite(opponentColor)) {
         winner = 0;
         reason = "Repetition (Sennichite)";
         std::cout << "\n>>> SENNICHITE! Game drawn by repetition. <<<\n";
         break;
      }

      whiteTurn = !whiteTurn;
   }

   std::cout << "\n========================================\n"
      << "Game Over: " << reason << "\n"
      << "========================================\n";
   std::cout << "Would you like the Network to train on this game? (y/n): ";
   char learnChoice;
   std::cin >> learnChoice;
   if ((learnChoice == 'y' || learnChoice == 'Y') && !trajectory.empty()) {
      const double gamma = 0.98;
      const double learningRate = 0.02;
      size_t T = trajectory.size();
      for (size_t t = 0; t < T; ++t) {
         const auto& step = trajectory[t];
         double terminalR = 0.0;
         if (winner != 0) {
            terminalR = (winner == 1) ? (step.isWhite ? 20.0 : -20.0)
               : (step.isWhite ? -20.0 : 20.0);
         }
         double G_t = step.stepReward + terminalR * std::pow(gamma, static_cast<double>(T - 1 - t));
         if (std::abs(G_t) < 1e-4) continue;

         std::vector<double> currentOut = nn.forward(step.boardInputs);
         double advantage = std::max(-1.0, std::min(1.0, G_t / 10.0));
         std::vector<double> output_errors(currentOut.size(), 0.0);

         output_errors[step.pieceIndex] -= advantage * (1.0 - currentOut[step.pieceIndex]);
         output_errors[40 + step.targetRow] -= advantage * (1.0 - currentOut[40 + step.targetRow]);
         output_errors[49 + step.targetCol] -= advantage * (1.0 - currentOut[49 + step.targetCol]);

         nn.backpropagate(output_errors, learningRate);
      }
      std::cout << "[SUCCESS] Training complete.\n";
   }
}

/************************************************************
 * MAIN MENU
 ************************************************************/
int main() {
   const std::string defaultFile = "shogi_weights2.txt";
   PrototypeNN nn(defaultFile);

   int choice = 0;
   while (choice != 6) {
      std::cout << "\n========================================\n"
         << "                Shogi NN\n"
         << "========================================\n"
         << " 1. Watch AI vs AI Match\n"
         << " 2. Play User vs AI Match\n"
         << " 3. Train AI via Self-Play\n"
         << " 4. Save Weights to File\n"
         << " 5. Load Weights from File\n"
         << " 6. Exit\n"
         << "========================================\n"
         << " Select Option (1-6): ";

      if (!(std::cin >> choice)) {
         std::cin.clear();
         std::cin.ignore(10000, '\n');
         continue;
      }

      if (choice == 1) {
         playGame(nn, nn, true, 0.0, 3000);
      }
      else if (choice == 2) {
         playUserVsNet(nn);
      }
      else if (choice == 3) {
         int games = 20;
         std::cout << "Enter number of training games: ";
         if (std::cin >> games && games > 0) {
            trainSelfPlay(nn, games);
         }
      }
      else if (choice == 4) {
         std::string filename;
         std::cout << "Enter save filename (Press Enter for '" << defaultFile << "'): ";
         std::cin.ignore();
         std::getline(std::cin, filename);
         if (filename.empty()) filename = defaultFile;
         nn.saveWeights(filename);
      }
      else if (choice == 5) {
         std::string filename;
         std::cout << "Enter load filename (Press Enter for '" << defaultFile << "'): ";
         std::cin.ignore();
         std::getline(std::cin, filename);
         if (filename.empty()) filename = defaultFile;
         nn.loadWeights(filename);
      }
      else if (choice == 6) {
         std::cout << "\nExiting ShogiNN. Goodbye!\n";
      }
      else {
         std::cout << "[ERROR] Please select an option from 1 to 6.\n";
      }
   }

   return 0;
}