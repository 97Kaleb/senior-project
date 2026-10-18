#pragma once
#include "neuron.h"
#include <cassert>

/*******************************************
* LAYER
* A collection of neurons which handle a
* piece of the thinking process.
********************************************/
class Layer {
private:
   // Attributes
   std::vector<Neuron*> neurons;
   Layer* next = nullptr;
   Layer* prev = nullptr;
   std::vector<double> output;

   // Setters
   void save_output(const std::vector<double>& output) {this->output = output;}
public:
   // Constructors
   // Hidden & output layers
   Layer(Layer* prev_layer, size_t num_neurons) : prev(prev_layer) {
      neurons.resize(num_neurons);
      output.resize(num_neurons);
      for (size_t n = 0; n < num_neurons; ++n) {
         neurons[n] = new Neuron(prev_layer->neurons.size());
      }
   }
   Layer(Layer* prev_layer, size_t num_neurons, const std::vector<std::vector<double>>& initial_weights, const std::vector<double>& biases) : prev(prev_layer) {
      assert(initial_weights.size() == num_neurons && biases.size() == num_neurons);
      neurons.resize(num_neurons);
      output.resize(num_neurons);
      for (size_t n = 0; n < num_neurons; ++n) {
         neurons[n] = new Neuron(initial_weights[n], biases[n]);
      }
   }
   // Input layer
   Layer(size_t num_neurons) {
      neurons.resize(num_neurons);
      output.resize(num_neurons);
      for (size_t n = 0; n < num_neurons; ++n) {
         neurons[n] = new Neuron(0); // Need to figure out how to handle input recognition for the input layer
      }
   }
   Layer(size_t num_neurons, const std::vector<double>& biases) {
      assert(biases.size() == num_neurons);
      neurons.resize(num_neurons);
      output.resize(num_neurons);
      for (size_t n = 0; n < num_neurons; ++n) {
         neurons[n] = new Neuron(0, biases[n]); // Need to figure out how to handle input recognition for the input layer
      }
   }
   // Destructor
   ~Layer() {
      for (Neuron* neuron : neurons) {
         delete neuron;
      }
   }

   // Methods
   std::vector<double> activate(const std::vector<double>& inputs);

   // Getters
   std::vector<double> get_output() const { return output; }
   Layer* get_prev() const { return prev; }
   Layer* get_next() const { return next; }
   const std::vector<Neuron*>& get_neurons() const { return neurons; }
   size_t get_num_neurons() const { return neurons.size();  }
   bool is_input_layer()    const { return prev == nullptr; }
   
   // Setters
   void set_next(Layer* next_layer) { next = next_layer; }
};