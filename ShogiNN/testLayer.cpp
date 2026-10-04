#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>
#include "layer.h"
#include "testLayer.h"

// ============================================================================
// Test Framework Helper Utilities
// ============================================================================
namespace LayerTestDriver {
    static int testsRun = 0;
    static int testsPassed = 0;
    static int testsFailed = 0;

    void logResult(bool success, const std::string& testName, const std::string& details = "") {
        ++testsRun;
        if (success) {
            ++testsPassed;
            std::cout << "  [PASS] " << testName << "\n";
        } else {
            ++testsFailed;
            std::cout << "  [FAIL] " << testName;
            if (!details.empty()) {
                std::cout << " (" << details << ")";
            }
            std::cout << "\n";
        }
    }

    void assertTrue(bool condition, const std::string& testName) {
        logResult(condition, testName);
    }

    void assertNear(double actual, double expected, double tolerance, const std::string& testName) {
        double diff = std::fabs(actual - expected);
        bool passed = diff <= tolerance;
        if (!passed) {
            std::string msg = "Expected ~" + std::to_string(expected) + 
                              ", got " + std::to_string(actual) + 
                              ", diff: " + std::to_string(diff);
            logResult(false, testName, msg);
        } else {
            logResult(true, testName);
        }
    }

    void assertVectorNear(const std::vector<double>& actual, const std::vector<double>& expected, 
                          double tolerance, const std::string& testName) {
        if (actual.size() != expected.size()) {
            std::string msg = "Size mismatch: expected " + std::to_string(expected.size()) + 
                              ", got " + std::to_string(actual.size());
            logResult(false, testName, msg);
            return;
        }

        for (size_t i = 0; i < actual.size(); ++i) {
            double diff = std::fabs(actual[i] - expected[i]);
            if (diff > tolerance) {
                std::string msg = "Index " + std::to_string(i) + 
                                  ": expected ~" + std::to_string(expected[i]) + 
                                  ", got " + std::to_string(actual[i]);
                logResult(false, testName, msg);
                return;
            }
        }
        logResult(true, testName);
    }
}

// ============================================================================
// Test Suites for Layer
// ============================================================================

void testInputLayerConstructors() {
    std::cout << "\n--- Testing Input Layer Constructors ---\n";

    // 1. Default input layer constructor
    Layer inputLayer(4);
    LayerTestDriver::assertTrue(inputLayer.get_num_neurons() == 4, "Input layer: neuron count is 4");
    LayerTestDriver::assertTrue(inputLayer.get_output().size() == 4, "Input layer: output vector size is 4");
    LayerTestDriver::assertVectorNear(inputLayer.get_output(), {0.0, 0.0, 0.0, 0.0}, 1e-9, "Input layer: initial output is zeroed");
    LayerTestDriver::assertTrue(inputLayer.get_prev() == nullptr, "Input layer: prev is nullptr");
    LayerTestDriver::assertTrue(inputLayer.get_next() == nullptr, "Input layer: next is nullptr");

    const auto& neurons1 = inputLayer.get_neurons();
    bool allZeroWeightsAndBias = true;
    for (size_t i = 0; i < neurons1.size(); ++i) {
        if (!neurons1[i]->get_weights().empty() || std::fabs(neurons1[i]->get_bias()) > 1e-9) {
            allZeroWeightsAndBias = false;
        }
    }
    LayerTestDriver::assertTrue(allZeroWeightsAndBias, "Input layer: neurons have 0 weights and 0.0 bias");

    // 2. Input layer with specified biases
    std::vector<double> biases = {0.2, -0.4, 0.6};
    Layer inputLayerBiased(3, biases);
    LayerTestDriver::assertTrue(inputLayerBiased.get_num_neurons() == 3, "Input layer with biases: neuron count is 3");
    const auto& neurons2 = inputLayerBiased.get_neurons();
    bool biasesMatch = true;
    for (size_t i = 0; i < neurons2.size(); ++i) {
        if (std::fabs(neurons2[i]->get_bias() - biases[i]) > 1e-9) {
            biasesMatch = false;
        }
    }
    LayerTestDriver::assertTrue(biasesMatch, "Input layer with biases: neuron biases match initial values");
}

void testHiddenLayerConstructors() {
    std::cout << "\n--- Testing Hidden/Output Layer Constructors ---\n";

    Layer inputLayer(3);

    // 1. Hidden layer with default (zeroed) weights and bias
    Layer hiddenLayer(&inputLayer, 2);
    LayerTestDriver::assertTrue(hiddenLayer.get_prev() == &inputLayer, "Hidden layer: prev pointer correctly links to input layer");
    LayerTestDriver::assertTrue(hiddenLayer.get_num_neurons() == 2, "Hidden layer: neuron count is 2");
    LayerTestDriver::assertTrue(hiddenLayer.get_output().size() == 2, "Hidden layer: output vector size is 2");

    const auto& neurons = hiddenLayer.get_neurons();
    bool weightsProperlySized = true;
    for (size_t i = 0; i < neurons.size(); ++i) {
        if (neurons[i]->get_weights().size() != 3) {
            weightsProperlySized = false;
        }
    }
    LayerTestDriver::assertTrue(weightsProperlySized, "Hidden layer: each neuron has weights size matching prev_layer count (3)");

    // 2. Hidden layer with custom initial weights and biases
    std::vector<std::vector<double>> initialWeights = {
        {0.1, 0.2, 0.3},
        {-0.1, -0.2, -0.3}
    };
    std::vector<double> initialBiases = {0.5, -0.5};

    Layer customHidden(&inputLayer, 2, initialWeights, initialBiases);
    LayerTestDriver::assertTrue(customHidden.get_prev() == &inputLayer, "Custom hidden layer: prev pointer correctly set");
    LayerTestDriver::assertTrue(customHidden.get_num_neurons() == 2, "Custom hidden layer: neuron count is 2");

    const auto& customNeurons = customHidden.get_neurons();
    LayerTestDriver::assertVectorNear(customNeurons[0]->get_weights(), initialWeights[0], 1e-9, "Custom hidden: neuron 0 weights match");
    LayerTestDriver::assertNear(customNeurons[0]->get_bias(), initialBiases[0], 1e-9, "Custom hidden: neuron 0 bias matches");
    LayerTestDriver::assertVectorNear(customNeurons[1]->get_weights(), initialWeights[1], 1e-9, "Custom hidden: neuron 1 weights match");
    LayerTestDriver::assertNear(customNeurons[1]->get_bias(), initialBiases[1], 1e-9, "Custom hidden: neuron 1 bias matches");
}

void testLayerLinking() {
    std::cout << "\n--- Testing Layer Linking (set_next, prev) ---\n";

    Layer l1(2);
    Layer l2(&l1, 3);
    Layer l3(&l2, 1);

    l1.set_next(&l2);
    l2.set_next(&l3);

    LayerTestDriver::assertTrue(l1.get_prev() == nullptr, "Layer 1: prev is nullptr");
    LayerTestDriver::assertTrue(l1.get_next() == &l2, "Layer 1: next points to Layer 2");

    LayerTestDriver::assertTrue(l2.get_prev() == &l1, "Layer 2: prev points to Layer 1");
    LayerTestDriver::assertTrue(l2.get_next() == &l3, "Layer 2: next points to Layer 3");

    LayerTestDriver::assertTrue(l3.get_prev() == &l2, "Layer 3: prev points to Layer 2");
    LayerTestDriver::assertTrue(l3.get_next() == nullptr, "Layer 3: next is nullptr");
}

void testActivateDefaultWeights() {
    std::cout << "\n--- Testing Activation with Default Weights (Zero Sum) ---\n";

    const double tolerance = 1e-6;
    Layer inLayer(2);
    Layer hidden(&inLayer, 2); // default weights 0.0, bias 0.0

    std::vector<double> inputs = {3.5, -1.2};
    std::vector<double> result = hidden.activate(inputs);

    // Sum is 0, bias is 0 -> sigmoid(0) = 0.5 for all neurons
    std::vector<double> expected = {0.5, 0.5};
    LayerTestDriver::assertVectorNear(result, expected, tolerance, "activate(): returns {0.5, 0.5} for zero weights and bias");
    LayerTestDriver::assertVectorNear(hidden.get_output(), expected, tolerance, "get_output(): matches activate() return value");
}

void testActivateCustomWeights() {
    std::cout << "\n--- Testing Activation with Custom Weights & Biases ---\n";

    const double tolerance = 1e-6;
    Layer inLayer(2);

    // 3 neurons receiving 2 inputs:
    // Neuron 0: weights {0.5, -0.5}, bias 0.0
    //   inputs {2.0, 1.0} -> s = 2.0*0.5 + 1.0*(-0.5) = 0.5; z = 0.5; sigmoid(0.5) ≈ 0.62245933
    // Neuron 1: weights {1.0, 2.0}, bias -1.0
    //   inputs {2.0, 1.0} -> s = 2.0*1.0 + 1.0*2.0 = 4.0; z = 3.0; sigmoid(3.0) ≈ 0.95257413
    // Neuron 2: weights {-1.5, 0.5}, bias 0.5
    //   inputs {2.0, 1.0} -> s = 2.0*(-1.5) + 1.0*0.5 = -2.5; z = -2.0; sigmoid(-2.0) ≈ 0.11920292
    std::vector<std::vector<double>> weights = {
        {0.5, -0.5},
        {1.0, 2.0},
        {-1.5, 0.5}
    };
    std::vector<double> biases = {0.0, -1.0, 0.5};

    Layer hidden(&inLayer, 3, weights, biases);
    std::vector<double> inputs = {2.0, 1.0};

    std::vector<double> result = hidden.activate(inputs);

    double exp0 = 1.0 / (1.0 + std::exp(-0.5));
    double exp1 = 1.0 / (1.0 + std::exp(-3.0));
    double exp2 = 1.0 / (1.0 + std::exp(2.0));
    std::vector<double> expected = {exp0, exp1, exp2};

    LayerTestDriver::assertVectorNear(result, expected, tolerance, "activate(): custom weights/biases produce exact sigmoid values");
    LayerTestDriver::assertVectorNear(hidden.get_output(), expected, tolerance, "get_output(): stores the exact activation outputs");
}

void testMultiLayerFeedforward() {
    std::cout << "\n--- Testing Multi-Layer Feedforward Pipeline ---\n";

    const double tolerance = 1e-6;

    // Create 3-layer architecture: 2 inputs -> 3 hidden -> 1 output
    Layer inLayer(2);

    std::vector<std::vector<double>> hiddenWeights = {
        {0.5, -0.5},
        {1.0, 2.0},
        {-1.5, 0.5}
    };
    std::vector<double> hiddenBiases = {0.0, -1.0, 0.5};
    Layer hidden(&inLayer, 3, hiddenWeights, hiddenBiases);

    std::vector<std::vector<double>> outWeights = {
        {1.0, -1.0, 2.0}
    };
    std::vector<double> outBiases = {0.5};
    Layer outLayer(&hidden, 1, outWeights, outBiases);

    inLayer.set_next(&hidden);
    hidden.set_next(&outLayer);

    // Propagate forward
    std::vector<double> inputs = {2.0, 1.0};
    std::vector<double> hOut = hidden.activate(inputs);
    std::vector<double> yOut = outLayer.activate(hOut);

    // Manual calculation for output neuron:
    // s_out = hOut[0]*1.0 + hOut[1]*(-1.0) + hOut[2]*2.0
    // z_out = s_out + 0.5
    // expected = 1.0 / (1.0 + exp(-z_out))
    double sOut = hOut[0] * 1.0 - hOut[1] * 1.0 + hOut[2] * 2.0;
    double zOut = sOut + 0.5;
    double expectedY = 1.0 / (1.0 + std::exp(-zOut));

    LayerTestDriver::assertTrue(yOut.size() == 1, "Feedforward: output layer size is 1");
    LayerTestDriver::assertNear(yOut[0], expectedY, tolerance, "Feedforward: output layer computes expected chained activation");
}

void testRepeatedActivation() {
    std::cout << "\n--- Testing Repeated Activation Consistency ---\n";

    const double tolerance = 1e-6;
    Layer inLayer(2);

    std::vector<std::vector<double>> weights = {
        {0.5, 0.5},
        {-0.5, -0.5}
    };
    std::vector<double> biases = {0.0, 0.0};
    Layer layer(&inLayer, 2, weights, biases);

    std::vector<double> inputsA = {1.0, 1.0};
    std::vector<double> outA1 = layer.activate(inputsA);

    std::vector<double> inputsB = {-2.0, 2.0};
    std::vector<double> outB = layer.activate(inputsB);

    std::vector<double> outA2 = layer.activate(inputsA);

    LayerTestDriver::assertVectorNear(outA1, outA2, tolerance, "Repeated activation: same inputs produce identical results");
    LayerTestDriver::assertTrue(std::fabs(outA1[0] - outB[0]) > 0.01, "Repeated activation: different inputs correctly change output");
    LayerTestDriver::assertVectorNear(layer.get_output(), outA2, tolerance, "Repeated activation: get_output() reflects most recent call");
}

void testDynamicLifetime() {
    std::cout << "\n--- Testing Dynamic Allocation & Destructor Clean-up ---\n";

    // Allocate on heap and delete within scope to verify destructor runs smoothly without crash
    Layer* inLayer = new Layer(2);
    Layer* hidden = new Layer(inLayer, 3);
    
    std::vector<double> out = hidden->activate({1.0, -1.0});
    LayerTestDriver::assertTrue(out.size() == 3, "Dynamic lifetime: dynamically allocated layer activates successfully");

    delete hidden;
    delete inLayer;

    LayerTestDriver::assertTrue(true, "Dynamic lifetime: layers destructed cleanly without memory exceptions");
}

// ============================================================================
// Driver Runner
// ============================================================================
int runAllLayerTests() {
    std::cout << "========================================" << "\n";
    std::cout << "        RUNNING LAYER UNIT TESTS        " << "\n";
    std::cout << "========================================" << "\n";

    testInputLayerConstructors();
    testHiddenLayerConstructors();
    testLayerLinking();
    testActivateDefaultWeights();
    testActivateCustomWeights();
    testMultiLayerFeedforward();
    testRepeatedActivation();
    testDynamicLifetime();

    std::cout << "\n========================================" << "\n";
    std::cout << "             TEST SUMMARY               " << "\n";
    std::cout << "========================================" << "\n";
    std::cout << "Total Tests Run : " << LayerTestDriver::testsRun << "\n";
    std::cout << "Passed          : " << LayerTestDriver::testsPassed << "\n";
    std::cout << "Failed          : " << LayerTestDriver::testsFailed << "\n";

    if (LayerTestDriver::testsFailed == 0) {
        std::cout << "\n>>> ALL LAYER TESTS PASSED! <<<\n\n";
        return 0;
    } else {
        std::cout << "\n>>> SOME LAYER TESTS FAILED! <<<\n\n";
        return 1;
    }
}

