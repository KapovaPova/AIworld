//
// Created by Aleksandr on 12/19/2026.
//

#include "random_brain.h"

RandomBrain::RandomBrain(unsigned seed) : rng(seed) {
}

std::vector<float> RandomBrain::think(const std::vector<float> &) {
    return {dist(rng), dist(rng)};
}

std::unique_ptr<Brain> RandomBrain::clone() const {
    return std::make_unique<RandomBrain>(*this);
}