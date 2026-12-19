//
// Created by Aleksandr on 12/19/2026.
//

#ifndef MAIN_NEURAL_BRAIN_H
#define MAIN_NEURAL_BRAIN_H

#include <memory>
#include <vector>
#include "brain.h"

class NeuralBrain : public Brain {
    int inputCount;
    int hiddenCount;
    int outputCount;
    std::vector<float> weights;

public:
    NeuralBrain(unsigned seed, int inputCount, int hiddenCount = 8, int outputCount = 2,
                float initSigma = 0.5f);

    // входы: значения лучей, последний вход = энергия
    // выходы: [0] = повернуть, [1] = двигаться вперёд, оба в -1..1
    std::vector<float> think(const std::vector<float> &inputs) override;

    std::unique_ptr<Brain> clone() const override;
};

#endif //MAIN_NEURAL_BRAIN_H
