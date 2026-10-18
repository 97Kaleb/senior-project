#include "prototypeNN.h"
#include "board.h"
#include "piece.h"
#include <random>
#include <cassert>

/*******************************************
 * CONSTRUCTORS
 ********************************************/
PrototypeNN::PrototypeNN() : PrototypeNN(1, 128) {}
PrototypeNN::PrototypeNN(size_t layerSizes[]) {
   // Input layer
   Layer* inputLayer = new Layer(400);
   layers.push_back(inputLayer);

   // Hidden layers
   for (int l = 0; l < sizeof(layerSizes) / sizeof(layerSizes[0]) - 1; ++l) {
      Layer* layer = new Layer(layerSizes[l], std::vector<double>(layerSizes[l], 0.0));
      if (layer->get_prev()) {
         layer->get_prev()->set_next(layer);
      }
      layers.push_back(layer);
   }

   // Output layer
   Layer* outputLayer = new Layer(layers.back(), 59);
   layers.back()->set_next(outputLayer);
   layers.push_back(outputLayer);
}

PrototypeNN::PrototypeNN(int num_hidden_layers, size_t hidden_size) {
   if (num_hidden_layers < 1) {
      num_hidden_layers = 1;
   }

   // Input layer
   Layer* inputLayer = new Layer(400);
   layers.push_back(inputLayer);

   // Hidden layer
   Layer* prev = inputLayer;
   for (int h = 0; h < num_hidden_layers; ++h) {
      Layer* hidden = new Layer(prev, hidden_size);
      prev->set_next(hidden);
      layers.push_back(hidden);
      prev = hidden;
   }

   // Output layer
   Layer* outputLayer = new Layer(prev, 59);
   prev->set_next(outputLayer);
   layers.push_back(outputLayer);

   initialize_random_weights();
}

/*******************************************
 * INITIALIZE RANDOM WEIGHTS
 * Randomly initializes the weights and biases
 * of all neurons in the network.
 ********************************************/
void PrototypeNN::initialize_random_weights() {
   std::mt19937 gen(42);
   std::uniform_real_distribution<double> dist(-0.2, 0.2);

   for (size_t l = 1; l < layers.size(); ++l) {
      const auto& neurons = layers[l]->get_neurons();
      size_t prev_size = layers[l - 1]->get_num_neurons();
      for (Neuron* neuron : neurons) {
         std::vector<double> deltas(prev_size);
         for (size_t w = 0; w < prev_size; ++w) {
            deltas[w] = dist(gen);
         }
         neuron->adjust_weights(deltas);
         neuron->adjust_bias(dist(gen));
      }
   }
}

/*******************************************
 * ENCODE
 * These methods translate the boardstate
 * into a format the neural net can parse.
 ********************************************/
uint16_t PrototypeNN::encodePiece(Piece* p) {
   if (!p) {
      return (9 << 2) | (9 << 6);
   }

   uint16_t color = p->getIsWhite() ? 1 : 0;
   uint16_t promo = p->getIsPromoted() ? 1 : 0;
   uint16_t row = p->getPosition().isValid() ? static_cast<uint16_t>(p->getPosition().getRow()) : 9;
   uint16_t col = p->getPosition().isValid() ? static_cast<uint16_t>(p->getPosition().getCol()) : 9;

   return (color & 0x1) | ((promo & 0x1) << 1) | ((row & 0xF) << 2) | ((col & 0xF) << 6);
}

std::vector<double> PrototypeNN::encodeBoard(Board& board) {
   std::vector<double> inputs(400, 0.0);
   for (int i = 0; i < 40; ++i) {
      uint16_t val = encodePiece(board.pieces[i]);
      for (int bit = 0; bit < 10; ++bit) {
         inputs[i * 10 + bit] = ((val >> bit) & 1) ? 1.0 : 0.0;
      }
   }
   return inputs;
}

/*******************************************
 * PROCESS
 * These methods handle the feedforward
 * process of the neural net.
 ********************************************/
std::vector<double> PrototypeNN::forward(const std::vector<double>& inputs) {
   assert(!layers.empty());
   std::vector<double> signal = inputs;
   for (Layer* layer : layers) {
      signal = layer->activate(signal);
   }
   return signal;
}

bool PrototypeNN::mask(const std::vector<double>& netOutput, Board& b, bool isWhite) {
   std::list<Move> legalMoves = b.getLegalMoves(isWhite);
   if (legalMoves.empty()) {
      return false; // No legal moves available
   }

   const Move* bestMove = nullptr;
   double bestScore = -1e9;

   for (const Move& move : legalMoves) {
      // Find piece index in b.pieces (0..39)
      int pieceIndex = -1;
      for (int i = 0; i < 40; ++i) {
         if (b.pieces[i] == move.piece) {
            pieceIndex = i;
            break;
         }
      }

      int targetRow = move.posTo.getRow();
      int targetCol = move.posTo.getCol();

      // Score this legal move by summing network preferences
      double score = netOutput[pieceIndex] + netOutput[40 + targetRow] + netOutput[49 + targetCol];

      if (score > bestScore) {
         bestScore = score;
         bestMove = &move;
      }
   }

   if (bestMove != nullptr) {
      Position targetPos = bestMove->posTo;
      bestMove->piece->executeMoveNet(targetPos, b);
      return true;
   }

   return false;
}

bool PrototypeNN::process(Board& board, bool whiteTurn) {
   std::vector<double> inputs = encodeBoard(board);
   std::vector<double> outputs = forward(inputs);
   return mask(outputs, board, whiteTurn);
}