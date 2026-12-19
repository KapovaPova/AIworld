//
// Created by Aleksandr on 12/19/2026.
//

#include "neural_brain.h"
#include <cmath>

NeuralBrain::NeuralBrain(int inputCount, int hiddenCount, int outputCount,
                         unsigned seed, float initRange)
    : inputCount(inputCount), hiddenCount(hiddenCount), outputCount(outputCount) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> dist(-initRange, initRange);
    int total = hiddenCount * (inputCount + 1) + outputCount * (hiddenCount + 1);
    weights.resize(total);
    for (float &w: weights) w = dist(rng);
}

std::vector<float> NeuralBrain::think(const std::vector<float> &inputs) {
    std::vector<float> hidden(hiddenCount);
    int idx = 0;
    for (int h = 0; h < hiddenCount; h++) {
        float sum = 0.f;
        for (int i = 0; i < inputCount; i++) sum += weights[idx++] * inputs[i];
        sum += weights[idx++];
        hidden[h] = std::tanh(sum);
    }

    std::vector<float> out(outputCount);
    for (int o = 0; o < outputCount; o++) {
        float sum = 0.f;
        for (int h = 0; h < hiddenCount; h++) sum += weights[idx++] * hidden[h];
        sum += weights[idx++];
        out[o] = std::tanh(sum);
    }
    return out;
}

std::unique_ptr<Brain> NeuralBrain::clone() const {
    return std::make_unique<NeuralBrain>(*this);
}

void NeuralBrain::mutate(std::mt19937 &rng, float rate, float strength) {
    std::uniform_real_distribution<float> chance(0.f, 1.f);
    std::normal_distribution<float> noise(0.f, strength);
    for (float &w: weights) {
        if (chance(rng) < rate) w += noise(rng);
    }
}
