#pragma once
#include <vector>

/*******************************************
* NEURON
* The basic unit of the neural network.
********************************************/
class Neuron {
private:
   // Attributes
   std::vector<double> input_weights;
   double bias;

public:
   // Constructors
   Neuron(const std::vector<double>& weights, double bias = 0.0) : input_weights(weights), bias(bias) {}
   Neuron(int input_size, double bias = 0.0) : bias(bias) {
      input_weights = std::vector<double>(input_size);
   }

   // Methods
   double activate(const std::vector<double>& inputs);

   // Setters
   void adjust_bias(const double bias_adjustment) { bias += bias_adjustment; }
   void adjust_weights(const std::vector<double>& weight_adjustments) {for (size_t n = 0; n < input_weights.size(); ++n)
                                                                          {input_weights[n] += weight_adjustments[n];}}

   // Getters
   std::vector<double> get_weights() const { return input_weights; }
   double get_bias() const { return bias; }
};

