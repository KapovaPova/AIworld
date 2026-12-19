//
// Created by Aleksandr on 12/19/2026.
//

#ifndef MAIN_SEEKER_BRAIN_H
#define MAIN_SEEKER_BRAIN_H

#include <memory>
#include "brain.h"

class SeekerBrain : public Brain {
    float searchTurn;
    float searchSpeed;

public:
    explicit SeekerBrain(float searchTurn = 0.5f, float searchSpeed = 0.5f);

    // входы: значения лучей, последний вход = энергия
    // выходы: [0] = повернуть, [1] = двигаться вперёд
    std::vector<float> think(const std::vector<float> &inputs) override;

    std::unique_ptr<Brain> clone() const override;
};

#endif //MAIN_SEEKER_BRAIN_H
