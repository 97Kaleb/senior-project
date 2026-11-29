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
   std::vector<double> weight_velocities; // Momentum velocity for weights
   double bias;
   double bias_velocity = 0.0;            // Momentum velocity for bias

public:
   // Constructors
   Neuron(const std::vector<double>& weights, double bias = 0.0)
      : input_weights(weights), bias(bias), weight_velocities(weights.size(), 0.0) {
   }

   Neuron(int input_size, double bias = 0.0)
      : bias(bias), input_weights(input_size, 0.0), weight_velocities(input_size, 0.0) {
   }

   // Methods
   double activate(const std::vector<double>& inputs, bool isOutput = false);

   // Setters with Momentum (beta = 0.9)
   void set_bias(double new_bias) {
      bias = new_bias;
      bias_velocity = 0.0;
   }
   void adjust_bias(const double bias_adjustment, double beta = 0.9) {
      bias_velocity = beta * bias_velocity + bias_adjustment;
      bias += bias_velocity;
   }

   void set_weights(const std::vector<double>& new_weights) {
      input_weights = new_weights;
      weight_velocities.assign(new_weights.size(), 0.0);
   }
   void adjust_weights(const std::vector<double>& weight_adjustments, double beta = 0.9);

   // Getters
   std::vector<double> get_weights() const { return input_weights; }
   double get_bias() const { return bias; }
};

