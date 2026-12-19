//
// Created by Aleksandr on 12/19/2026.
//

#include "seeker_brain.h"
#include <algorithm>

SeekerBrain::SeekerBrain(float searchTurn, float searchSpeed)
    : searchTurn(searchTurn), searchSpeed(searchSpeed) {
}

std::vector<float> SeekerBrain::think(const std::vector<float> &inputs) {
    int rays = static_cast<int>(inputs.size()) - 1;
    int best = -1;
    float bestValue = 0.f;
    for (int i = 0; i < rays; i++) {
        if (inputs[i] > bestValue) {
            bestValue = inputs[i];
            best = i;
        }
    }

    if (best < 0) {
        return {searchTurn, searchSpeed};
    }

    float center = (rays - 1) / 2.f;
    float turn = center > 0.f ? (best - center) / center : 0.f;
    return {std::clamp(turn, -1.f, 1.f), 1.f};
}

std::unique_ptr<Brain> SeekerBrain::clone() const {
    return std::make_unique<SeekerBrain>(*this);
}
