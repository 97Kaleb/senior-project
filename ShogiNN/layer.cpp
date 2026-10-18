#include "layer.h"

/*******************************************
* ACTIVATE
* Triggers the activation of all neurons in
* the layer and returns their outputs.
********************************************/
std::vector<double> Layer::activate(const std::vector<double>& inputs) {
   if (is_input_layer()) {
      // Input layer
      assert(inputs.size() == get_num_neurons());
      return inputs;
   }

   // Hidden/output layer
   for (size_t n = 0; n < get_num_neurons(); ++n) {
      output[n] = neurons[n]->activate(inputs);
   }
   save_output(output);
   return output;
}