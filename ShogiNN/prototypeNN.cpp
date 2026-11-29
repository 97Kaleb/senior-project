#include "prototypeNN.h"
#include "board.h"
#include "piece.h"
#include <random>
#include <cassert>
#include <fstream>
#include <iomanip>
#include <iostream>

/*******************************************
 * CONSTRUCTORS
 *******************************************/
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

PrototypeNN::PrototypeNN(const std::string& filename) {
   if (!loadWeights(filename)) {
      std::cout << "[INFO] Fallback: Initializing default network (400 -> 512 -> 256-> 128 -> 64 -> 59)...\n";
      // Fallback to default architecture if file doesn't exist
      Layer* inputLayer = new Layer(400);
      Layer* hiddenLayer1 = new Layer(inputLayer, 512);
      Layer* hiddenLayer2 = new Layer(hiddenLayer1, 256);
      Layer* hiddenLayer3 = new Layer(hiddenLayer2, 128);
      Layer* hiddenLayer4 = new Layer(hiddenLayer3, 64);
      Layer* outputLayer = new Layer(hiddenLayer4, 59);

      inputLayer->set_next(hiddenLayer1);
      hiddenLayer1->set_next(hiddenLayer2);
      hiddenLayer2->set_next(hiddenLayer3);
      hiddenLayer3->set_next(hiddenLayer4);
      hiddenLayer4->set_next(outputLayer);

      layers.push_back(inputLayer);
      layers.push_back(hiddenLayer1);
      layers.push_back(hiddenLayer2);
      layers.push_back(hiddenLayer3);
      layers.push_back(hiddenLayer4);
      layers.push_back(outputLayer);

      initialize_random_weights();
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

/*******************************************
 * MASK
 * Filters out illegal moves.
 ********************************************/
bool PrototypeNN::mask(const std::vector<double>& netOutput, Board& b, bool isWhite, double epsilon) {
   std::list<Move> legalMoves = b.getLegalMoves(isWhite);
   if (legalMoves.empty()) {
      return false; // No legal moves available
   }
   // Epsilon-greedy exploration during training
   if (epsilon > 0.0) {
      static std::mt19937 rng(std::random_device{}());
      std::uniform_real_distribution<double> dist(0.0, 1.0);
      if (dist(rng) < epsilon) {
         std::uniform_int_distribution<size_t> moveDist(0, legalMoves.size() - 1);
         auto it = legalMoves.begin();
         std::advance(it, moveDist(rng));
         Position targetPos = it->posTo;
         it->piece->executeMoveNet(targetPos, b);
         return true;
      }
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

      // Penalize moves that repeat previously seen board states
      int repCount = b.getMoveRepetitionCount(move, isWhite);
      if (repCount > 0) {
         score -= 1.0 * (repCount * repCount);
      }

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

/*******************************************
 * INITIALIZE RANDOM WEIGHTS
 * Randomly initializes weights and biases
 * of all neurons across all non-input layers.
 ********************************************/
void PrototypeNN::initialize_random_weights(unsigned int seed) {
   std::mt19937 gen(seed);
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
 * SAVE WEIGHTS
 * Exports the network topology, biases, and
 * weights to an ASCII text file.
 ********************************************/
bool PrototypeNN::saveWeights(const std::string& filename) const {
   std::ofstream file(filename);
   if (!file.is_open()) {
      std::cerr << "[ERROR] Could not open file for writing: " << filename << "\n";
      return false;
   }
   // Header & Layer sizes
   file << "SHOGI_NN_WEIGHTS_V2\n";
   file << layers.size() << "\n";
   for (size_t l = 0; l < layers.size(); ++l) {
      file << layers[l]->get_num_neurons() << (l + 1 < layers.size() ? " " : "\n");
   }
   // Export Biases and Weights
   file << std::setprecision(16);
   for (size_t l = 1; l < layers.size(); ++l) {
      const auto& neurons = layers[l]->get_neurons();
      for (Neuron* neuron : neurons) {
         file << neuron->get_bias();
         const auto& weights = neuron->get_weights();
         for (double w : weights) {
            file << " " << w;
         }
         file << "\n";
      }
   }
   file.close();
   file.fail() ? std::cerr << "[ERROR] Failed to write weights to file: " << filename << "\n" : std::cout << "[SUCCESS] Weights saved successfully to " << filename << "\n";
   return true;
}

/*******************************************
 * LOAD WEIGHTS
 * Dynamically reconstructs the layers based on
 * the file's topology and loads all parameters.
 ********************************************/
bool PrototypeNN::loadWeights(const std::string& filename) {
   std::ifstream file(filename);
   if (!file.is_open()) {
      std::cerr << "[ERROR] Could not open weight file: " << filename << "\n";
      return false;
   }
   // Validate file header
   std::string header;
   file >> header;
   if (header != "SHOGI_NN_WEIGHTS_V2") {
      std::cerr << "[ERROR] Invalid weight file header: " << header << "\n";
      return false;
   }
   // Read topology
   size_t numLayers = 0;
   if (!(file >> numLayers)) {
      std::cerr << "[ERROR] Invalid layer count in file: " << numLayers << "\n";
      return false;
   }
   std::vector<size_t> layerSizes(numLayers);
   for (size_t l = 0; l < numLayers; ++l) {
      if (!(file >> layerSizes[l])) {
         std::cerr << "[ERROR] Could not read layer size for layer " << l << "\n";
         return false;
      }
   }
   if (layerSizes.front() != 400 || layerSizes.back() != 59) {
      std::cerr << "[ERROR] File topology is incompatible with ShogiNN (Input must be 400, Output must be 59).\n";
      return false;
   }
   // Construct layers
   for (Layer* layer : layers) {
      delete layer;
   }
   layers.clear();
   Layer* inputLayer = new Layer(layerSizes[0]);
   layers.push_back(inputLayer);
   Layer* prev = inputLayer;
   for (size_t l = 1; l < numLayers; ++l) {
      Layer* current = new Layer(prev, layerSizes[l]);
      prev->set_next(current);
      layers.push_back(current);
      prev = current;
   }
   // Read biases and weights and populate the new layers
   for (size_t l = 1; l < layers.size(); ++l) {
      size_t prevSize = layers[l - 1]->get_num_neurons();
      const auto& neurons = layers[l]->get_neurons();
      for (Neuron* neuron : neurons) {
         double b = 0.0;
         if (!(file >> b)) {
            std::cerr << "[ERROR] Unexpected EOF while reading bias in layer " << l << "\n";
            return false;
         }
         std::vector<double> w(prevSize);
         for (size_t i = 0; i < prevSize; ++i) {
            if (!(file >> w[i])) {
               std::cerr << "[ERROR] Unexpected EOF while reading weights in layer " << l << "\n";
               return false;
            }
         }
         neuron->set_bias(b);
         neuron->set_weights(w);
      }
   }
   file.close();
   std::cout << "[SUCCESS] Network topology (";
   for (size_t l = 0; l < layerSizes.size(); ++l) {
      std::cout << layerSizes[l] << (l + 1 < layerSizes.size() ? " -> " : "");
   }
   std::cout << ") and weights loaded from " << filename << "\n";
   return true;
}

/*******************************************
 * PROCESS
 * Combines encoding, feedforward, and masking
 * to select and execute a move.
 ********************************************/
bool PrototypeNN::process(Board& board, bool whiteTurn, double epsilon) {
   std::vector<double> inputs = encodeBoard(board);
   std::vector<double> outputs = forward(inputs);
   return mask(outputs, board, whiteTurn, epsilon);
}

/*******************************************
 * BACKPROPAGATE
 * Adjusts all layers' weights and biases.
 ********************************************/
void PrototypeNN::backpropagate(const std::vector<double>& output_errors, double learning_rate) {
   assert(layers.size() >= 2);
   size_t outputLayerIdx = layers.size() - 1;
   assert(output_errors.size() == layers[outputLayerIdx]->get_num_neurons());

   // deltas will store (error * derivative) for each neuron in the current layer
   std::vector<double> current_deltas(layers[outputLayerIdx]->get_num_neurons());

   // Calculate deltas for the output layer
   const auto& outputNeurons = layers[outputLayerIdx]->get_neurons();
   const auto& outputActs = layers[outputLayerIdx]->get_output();
   for (size_t i = 0; i < outputNeurons.size(); ++i) {
      double y = outputActs[i];
      double derivative = y * (1.0 - y);
      current_deltas[i] = output_errors[i] * derivative;
   }

   // Propagate backward through layers
   for (size_t l = outputLayerIdx; l >= 1; --l) {
      Layer* currentLayer = layers[l];
      Layer* prevLayer = layers[l - 1];
      const auto& currentNeurons = currentLayer->get_neurons();
      const auto& prevActs = prevLayer->get_output();
      size_t prevSize = prevLayer->get_num_neurons();

      // If a hidden layer precedes this one, calculate its deltas before modifying current weights
      std::vector<double> prev_deltas;
      if (l > 1) {
         prev_deltas.resize(prevSize, 0.0);
         for (size_t j = 0; j < prevSize; ++j) {
            double sum_weighted_deltas = 0.0;
            for (size_t i = 0; i < currentNeurons.size(); ++i) {
               sum_weighted_deltas += current_deltas[i] * currentNeurons[i]->get_weights()[j];
            }
            double prev_y = prevActs[j];
            double prev_derivative = (prev_y > 0.0) ? 1.0 : 0.01;
            prev_deltas[j] = sum_weighted_deltas * prev_derivative;
         }
      }

      // Update weights and biases for currentLayer
      for (size_t i = 0; i < currentNeurons.size(); ++i) {
         double delta = current_deltas[i];

         // Bias adjustment
         currentNeurons[i]->adjust_bias(-learning_rate * delta);

         // Weight adjustments
         std::vector<double> weight_deltas(prevSize);
         for (size_t j = 0; j < prevSize; ++j) {
            weight_deltas[j] = -learning_rate * delta * prevActs[j];
         }
         currentNeurons[i]->adjust_weights(weight_deltas);
      }

      // Move to previous layer deltas
      if (l > 1) {
         current_deltas = std::move(prev_deltas);
      }
   }
}

/*******************************************
 * TRAIN STEP
 * Runs a single forward pass, computes output
 * error against targets, backpropagates, and
 * returns the Mean Squared Error loss.
 ********************************************/
double PrototypeNN::train_step(const std::vector<double>& inputs, const std::vector<double>& target_outputs, double learning_rate) {
   std::vector<double> actual_outputs = forward(inputs);
   assert(actual_outputs.size() == target_outputs.size());

   std::vector<double> errors(actual_outputs.size());
   double loss = 0.0;
   for (size_t i = 0; i < actual_outputs.size(); ++i) {
      errors[i] = actual_outputs[i] - target_outputs[i];
      loss += 0.5 * errors[i] * errors[i];
   }

   backpropagate(errors, learning_rate);
   return loss;
}