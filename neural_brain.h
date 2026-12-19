//
// Created by Aleksandr on 12/19/2026.
//

#ifndef MAIN_NEURAL_BRAIN_H
#define MAIN_NEURAL_BRAIN_H

#include <random>
#include "brain.h"

class NeuralBrain : public Brain {
    int inputCount;
    int hiddenCount;
    int outputCount;
    // для каждого нейрона: веса входов, затем смещение; сначала скрытый слой, потом выходной
    std::vector<float> weights;

public:
    NeuralBrain(int inputCount, int hiddenCount, int outputCount,
                unsigned seed, float initRange = 1.f);

    std::vector<float> think(const std::vector<float> &inputs) override;

    std::unique_ptr<Brain> clone() const override;

    void mutate(std::mt19937 &rng, float rate, float strength) override;
};

#endif //MAIN_NEURAL_BRAIN_H
