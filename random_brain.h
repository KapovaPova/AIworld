//
// Created by Aleksandr on 12/19/2026.
//

#ifndef MAIN_RANDOM_BRAIN_H
#define MAIN_RANDOM_BRAIN_H

#include <random>
#include "brain.h"

// Заглушка: игнорирует входы, возвращает случайные выходы от -1 до 1
class RandomBrain : public Brain {
    std::mt19937 rng;
    std::uniform_real_distribution<float> dist{-1.f, 1.f};

public:
    RandomBrain(unsigned seed) : rng(seed) {}

    std::vector<float> think(const std::vector<float> &) override {
        // выходы: [0] = повернуть, [1] = двигаться вперёд
        return {dist(rng), dist(rng)};
    }
};

#endif //MAIN_RANDOM_BRAIN_H
