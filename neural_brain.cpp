//
// Created by Aleksandr on 12/19/2026.
//

#include "neural_brain.h"
#include <cmath>
#include <random>

NeuralBrain::NeuralBrain(unsigned seed, int inputCount, int hiddenCount, int outputCount,
                         float initSigma)
    : inputCount(inputCount), hiddenCount(hiddenCount), outputCount(outputCount) {
    // +1 на каждый нейрон: bias
    int total = (inputCount + 1) * hiddenCount + (hiddenCount + 1) * outputCount;
    weights.resize(total);

    std::mt19937 rng(seed);
    std::normal_distribution dist(0.f, initSigma);
    for (float &w: weights) w = dist(rng);
}

std::vector<float> NeuralBrain::think(const std::vector<float> &inputs) {
    std::vector<float> hidden(hiddenCount);
    size_t idx = 0;

    for (int h = 0; h < hiddenCount; h++) {
        float sum = 0.f;
        for (int i = 0; i < inputCount; i++) sum += inputs[i] * weights[idx++];
        sum += weights[idx++];
        hidden[h] = std::tanh(sum);
    }

    std::vector<float> outputs(outputCount);
    for (int o = 0; o < outputCount; o++) {
        float sum = 0.f;
        for (int h = 0; h < hiddenCount; h++) sum += hidden[h] * weights[idx++];
        sum += weights[idx++];
        outputs[o] = std::tanh(sum);
    }
    return outputs;
}

std::unique_ptr<Brain> NeuralBrain::clone() const {
    return std::make_unique<NeuralBrain>(*this);
}