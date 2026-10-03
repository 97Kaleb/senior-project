#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>
#include "neuron.h"
#include "testNeuron.h"

// ============================================================================
// Test Framework Helper Utilities
// ============================================================================
namespace TestDriver {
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
// Test Suites for Neuron
// ============================================================================

void testConstructorWithSize() {
    std::cout << "\n--- Testing Constructor (Size & Bias) ---\n";

    // Default bias should be 0.0, weights initialized to size with 0.0 values
    Neuron n1(3);
    TestDriver::assertTrue(n1.get_weights().size() == 3, "Size constructor: weights size matches input size (3)");
    TestDriver::assertNear(n1.get_bias(), 0.0, 1e-9, "Size constructor: default bias is 0.0");
    TestDriver::assertVectorNear(n1.get_weights(), {0.0, 0.0, 0.0}, 1e-9, "Size constructor: weights default to 0.0");

    // Custom bias
    Neuron n2(4, 2.5);
    TestDriver::assertTrue(n2.get_weights().size() == 4, "Size constructor: weights size matches input size (4)");
    TestDriver::assertNear(n2.get_bias(), 2.5, 1e-9, "Size constructor: custom bias (2.5) preserved");

    // Zero input size
    Neuron n3(0, -1.0);
    TestDriver::assertTrue(n3.get_weights().empty(), "Size constructor: 0 inputs creates empty weight vector");
    TestDriver::assertNear(n3.get_bias(), -1.0, 1e-9, "Size constructor: negative bias (-1.0) preserved");
}

void testConstructorWithWeights() {
    std::cout << "\n--- Testing Constructor (Initial Weights & Bias) ---\n";

    std::vector<double> weights = {0.5, -1.2, 3.14};
    
    // Custom weights with default bias (0.0)
    Neuron n1(weights);
    TestDriver::assertVectorNear(n1.get_weights(), weights, 1e-9, "Weights constructor: copies initial weights");
    TestDriver::assertNear(n1.get_bias(), 0.0, 1e-9, "Weights constructor: default bias is 0.0");

    // Custom weights with specified bias
    Neuron n2(weights, -0.75);
    TestDriver::assertVectorNear(n2.get_weights(), weights, 1e-9, "Weights constructor: copies weights with custom bias");
    TestDriver::assertNear(n2.get_bias(), -0.75, 1e-9, "Weights constructor: custom bias (-0.75) preserved");
}

void testAdjustBias() {
    std::cout << "\n--- Testing Bias Adjustment ---\n";

    Neuron n(2, 1.0);
    TestDriver::assertNear(n.get_bias(), 1.0, 1e-9, "Initial bias set to 1.0");

    // Positive adjustment
    n.adjust_bias(0.5);
    TestDriver::assertNear(n.get_bias(), 1.5, 1e-9, "Adjust bias +0.5 -> 1.5");

    // Negative adjustment
    n.adjust_bias(-2.0);
    TestDriver::assertNear(n.get_bias(), -0.5, 1e-9, "Adjust bias -2.0 -> -0.5");

    // Zero adjustment
    n.adjust_bias(0.0);
    TestDriver::assertNear(n.get_bias(), -0.5, 1e-9, "Adjust bias +0.0 -> -0.5 (unchanged)");
}

void testAdjustWeights() {
    std::cout << "\n--- Testing Weight Adjustments ---\n";

    std::vector<double> initialWeights = {1.0, -2.0, 0.5};
    Neuron n(initialWeights);

    // First adjustment
    std::vector<double> delta1 = {0.2, 0.5, -0.1};
    n.adjust_weights(delta1);
    TestDriver::assertVectorNear(n.get_weights(), {1.2, -1.5, 0.4}, 1e-9, "Weights adjusted by delta1");

    // Second (cumulative) adjustment
    std::vector<double> delta2 = {-0.2, 1.5, 0.6};
    n.adjust_weights(delta2);
    TestDriver::assertVectorNear(n.get_weights(), {1.0, 0.0, 1.0}, 1e-9, "Weights cumulative adjustment by delta2");
}

void testActivate() {
    std::cout << "\n--- Testing Activate Method (Sigmoid) ---\n";

    const double tolerance = 1e-6;

    // Case 1: Weighted sum = 0 and bias = 0 -> output must be sigmoid(0) = 0.5
    {
        Neuron n(2, 0.0); // weights are {0.0, 0.0}
        double output = n.activate({3.0, -5.0});
        TestDriver::assertNear(output, 0.5, tolerance, "activate(): 0.0 weighted sum and 0 bias gives 0.5");
    }

    // Case 2: Known values with 1 input
    // input = 1.0, weight = 1.0, bias = 0.0
    // sum = 1.0 -> 1.0 / (1.0 + exp(-1.0)) ≈ 0.7310585786
    {
        std::vector<double> weights = {1.0};
        Neuron n(weights, 0.0);
        double output = n.activate({1.0});
        double expected = 1.0 / (1.0 + std::exp(-1.0));
        TestDriver::assertNear(output, expected, tolerance, "activate(): single input w=1, x=1 -> ~0.731059");
    }

    // Case 3: Multiple inputs with positive sum and zero bias
    // weights = {0.5, 1.5}, inputs = {2.0, 2.0} -> s = 1.0 + 3.0 = 4.0
    // output = 1.0 / (1.0 + exp(-4.0)) ≈ 0.98201379
    {
        std::vector<double> weights = {0.5, 1.5};
        Neuron n(weights, 0.0);
        double output = n.activate({2.0, 2.0});
        double expected = 1.0 / (1.0 + std::exp(-4.0));
        TestDriver::assertNear(output, expected, tolerance, "activate(): multi-input positive sum (s=4.0)");
    }

    // Case 4: Multiple inputs with negative sum and zero bias
    // weights = {-1.0, 0.5}, inputs = {3.0, 2.0} -> s = -3.0 + 1.0 = -2.0
    // output = 1.0 / (1.0 + exp(2.0)) ≈ 0.11920292
    {
        std::vector<double> weights = {-1.0, 0.5};
        Neuron n(weights, 0.0);
        double output = n.activate({3.0, 2.0});
        double expected = 1.0 / (1.0 + std::exp(2.0));
        TestDriver::assertNear(output, expected, tolerance, "activate(): multi-input negative sum (s=-2.0)");
    }

    // Case 5: Bias shifting sum back to 0
    // inputs = {2.0}, weights = {1.5} -> s = 3.0, bias = -3.0 -> s + bias = 0 -> output = 0.5
    {
        std::vector<double> weights = {1.5};
        Neuron n(weights, -3.0);
        double output = n.activate({2.0});
        TestDriver::assertNear(output, 0.5, tolerance, "activate(): bias cancels weighted sum (s + bias = 0) -> 0.5");
    }

    // Case 6: Bias contribution
    // inputs = {1.0, -1.0}, weights = {2.0, 1.0} -> s = 1.0, bias = 0.5 -> s + bias = 1.5
    // output = 1.0 / (1.0 + exp(-1.5)) ≈ 0.81757448
    {
        std::vector<double> weights = {2.0, 1.0};
        Neuron n(weights, 0.5);
        double output = n.activate({1.0, -1.0});
        double expected = 1.0 / (1.0 + std::exp(-1.5));
        TestDriver::assertNear(output, expected, tolerance, "activate(): s=1.0 with bias=0.5 -> ~0.817574");
    }

    // Case 7: Symmetry property: sigmoid(z) + sigmoid(-z) == 1.0
    {
        std::vector<double> weights = {1.2, -0.8};
        Neuron nPositive(weights, 0.5);
        Neuron nNegative({-1.2, 0.8}, -0.5);
        std::vector<double> inputs = {2.0, 1.5};

        double outPos = nPositive.activate(inputs);
        double outNeg = nNegative.activate(inputs);
        TestDriver::assertNear(outPos + outNeg, 1.0, tolerance, "activate(): symmetry property sigmoid(z) + sigmoid(-z) == 1.0");
    }
}

void testEdgeCases() {
    std::cout << "\n--- Testing Edge Cases & Bounds ---\n";

    const double tolerance = 1e-6;

    // Extreme positive saturation
    {
        std::vector<double> weights = {100.0};
        Neuron n(weights, 0.0);
        double output = n.activate({1.0});
        TestDriver::assertTrue(output > 0.999999 && output <= 1.0, "activate(): saturated high approaches 1.0");
    }

    // Extreme negative saturation
    {
        std::vector<double> weights = {-100.0};
        Neuron n(weights, 0.0);
        double output = n.activate({1.0});
        TestDriver::assertTrue(output < 0.000001 && output >= 0.0, "activate(): saturated low approaches 0.0");
    }

    // Output range check: always strictly in (0, 1)
    {
        Neuron n(3, -5.0);
        double output = n.activate({0.0, 0.0, 0.0});
        TestDriver::assertTrue(output > 0.0 && output < 1.0, "activate(): output is within strictly open interval (0, 1)");
    }
}

// ============================================================================
// Driver Runner
// ============================================================================
int runAllNeuronTests() {
    std::cout << "========================================" << "\n";
    std::cout << "       RUNNING NEURON UNIT TESTS        " << "\n";
    std::cout << "========================================" << "\n";

    testConstructorWithSize();
    testConstructorWithWeights();
    testAdjustBias();
    testAdjustWeights();
    testActivate();
    testEdgeCases();

    std::cout << "\n========================================" << "\n";
    std::cout << "             TEST SUMMARY               " << "\n";
    std::cout << "========================================" << "\n";
    std::cout << "Total Tests Run : " << TestDriver::testsRun << "\n";
    std::cout << "Passed          : " << TestDriver::testsPassed << "\n";
    std::cout << "Failed          : " << TestDriver::testsFailed << "\n";

    if (TestDriver::testsFailed == 0) {
        std::cout << "\n>>> ALL NEURON TESTS PASSED! <<<\n\n";
        return 0;
    } else {
        std::cout << "\n>>> SOME TESTS FAILED! <<<\n\n";
        return 1;
    }
}
