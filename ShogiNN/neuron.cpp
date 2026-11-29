#include "neuron.h"
#include <cmath>

/*******************************************
* ACTIVATE
* Applies input weights and returns the
* neuron's output based on the threshold.
********************************************/
double Neuron::activate(const std::vector<double>& inputs, bool isOutput) {
   double s = 0.0;
   for (size_t n = 0; n < inputs.size(); ++n) {
      s += inputs[n] * input_weights[n];
   }
   double z = s + bias;
   if (isOutput) {
      return 1.0 / (1.0 + exp(-z));
   }
   else {
      return z > 0.0 ? z : 0.01 * z;
   }
}

/*******************************************
* ADJUST WEIGHTS
* Applies weight adjustments to a neuron's
* inputs.
*********************************************/
void Neuron::adjust_weights(const std::vector<double>& weight_adjustments, double beta) {
   if (weight_velocities.size() != input_weights.size()) {
      weight_velocities.assign(input_weights.size(), 0.0);
   }
   for (size_t n = 0; n < input_weights.size(); ++n) {
      weight_velocities[n] = beta * weight_velocities[n] + weight_adjustments[n];
      input_weights[n] += weight_velocities[n];
   }
}