#include "neuron.h"
#include <cmath>

/*******************************************
* ACTIVATE
* Applies input weights and returns the
* neuron's output based on the threshold.
********************************************/
double Neuron::activate(const std::vector<double>& inputs) {
   double s = 0;
   for (size_t n = 0; n < inputs.size(); ++n) {
      s += inputs[n] * input_weights[n];
   }
   return 1.0 / (1 + exp(-s - bias));
}