#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>
#include "layer.h"
class Board;
class Piece;

/*******************************************
* PROTOTYPENN
* An early prototype of the neural net.
********************************************/
class PrototypeNN {
private:
   std::vector<Layer*> layers;
   void initialize_random_weights();
   bool mask(const std::vector<double>& netOutput, Board& b, bool whiteTurn);
public:
   // Constructors
   PrototypeNN();
   PrototypeNN(size_t layers[]);
   PrototypeNN(int num_hidden_layers, size_t hidden_size);

   PrototypeNN(const PrototypeNN&) = delete;
   PrototypeNN& operator=(const PrototypeNN&) = delete;
   
   // Destructor
   ~PrototypeNN() { for (Layer* layer : layers) { delete layer; } }
   
   // Encoding methods
   static uint16_t encodePiece(Piece* p);
   static std::vector<double> encodeBoard(Board& board);
   
   // Network feedforward
   std::vector<double> forward(const std::vector<double>& inputs);
   
   // Process board state into 59 raw output activations
   bool process(Board& board, bool whiteTurn);
   
   // Getters
   const std::vector<Layer*>& get_layers() const { return layers; }
};