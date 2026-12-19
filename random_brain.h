//
// Created by Aleksandr on 12/19/2026.
//

#ifndef MAIN_RANDOM_BRAIN_H
#define MAIN_RANDOM_BRAIN_H

#include <memory>
#include <random>
#include "brain.h"

class RandomBrain : public Brain {
    std::mt19937 rng;
    std::uniform_real_distribution<float> dist{-1.f, 1.f};

public:
    explicit RandomBrain(unsigned seed);

    // выходы: [0] = повернуть, [1] = двигаться вперёд
    std::vector<float> think(const std::vector<float> &inputs) override;

    std::unique_ptr<Brain> clone() const override;
};

#endif //MAIN_RANDOM_BRAIN_H
