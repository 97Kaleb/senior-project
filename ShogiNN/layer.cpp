#include "layer.h"

/*******************************************
* ACTIVATE
* Triggers the activation of all neurons in
* the layer and returns their outputs.
********************************************/
std::vector<double> Layer::activate(const std::vector<double>& inputs) {
   if (is_input_layer()) {
      assert(inputs.size() == get_num_neurons());
      save_output(inputs);
      return inputs;
   }
   bool isOutput = is_output_layer();
   for (size_t n = 0; n < get_num_neurons(); ++n) {
      output[n] = neurons[n]->activate(inputs, isOutput);
   }
   save_output(output);
   return output;
}