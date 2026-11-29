#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>
#include "layer.h"
class Board;
class Piece;

class PrototypeNN {
private:
   std::vector<Layer*> layers;
   bool mask(const std::vector<double>& netOutput, Board& b, bool whiteTurn, double epsilon = 0.0);

public:
   // Constructors
   PrototypeNN();
   PrototypeNN(size_t layers[]);
   PrototypeNN(int num_hidden_layers, size_t hidden_size);
   PrototypeNN(const std::string& filename);
   PrototypeNN(const PrototypeNN&) = delete;
   PrototypeNN& operator=(const PrototypeNN&) = delete;

   // Destructor
   ~PrototypeNN() { for (Layer* layer : layers) { delete layer; } }

   // Weight Initialization & Persistence
   void initialize_random_weights(unsigned int seed = 42);
   bool saveWeights(const std::string& filename) const;
   bool loadWeights(const std::string& filename);

   // Encoding methods
   static uint16_t encodePiece(Piece* p);
   static std::vector<double> encodeBoard(Board& board);

   // Network feedforward
   std::vector<double> forward(const std::vector<double>& inputs);

   // Training & Backpropagation
   void backpropagate(const std::vector<double>& output_errors, double learning_rate);
   double train_step(const std::vector<double>& inputs, const std::vector<double>& target_outputs, double learning_rate);

   // Process board state into 59 raw outputs
   bool process(Board& board, bool whiteTurn, double epsilon = 0.0);

   // Getters
   const std::vector<Layer*>& get_layers() const { return layers; }
};