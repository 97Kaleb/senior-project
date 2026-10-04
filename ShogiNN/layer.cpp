#include "layer.h"

/*******************************************
* ACTIVATE
* Triggers the activation of all neurons in
* the layer and returns their outputs.
********************************************/
std::vector<double> Layer::activate(const std::vector<double>& inputs) {
   for (size_t n = 0; n < neurons.size(); ++n) {
      output[n] = neurons[n]->activate(inputs);
   }
   save_output(output);
   return output;
}