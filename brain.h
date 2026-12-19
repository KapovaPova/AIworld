//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_BRAIN_H
#define MAIN_BRAIN_H

#include <vector>
#include <memory>
#include <random>

class Brain {
public:
    virtual ~Brain() = default;

    // входы (что существо чувствует) -> выходы (что решило сделать)
    virtual std::vector<float> think(const std::vector<float> &inputs) = 0;

    // копия мозга; nullptr = этот мозг не размножается
    virtual std::unique_ptr<Brain> clone() const { return nullptr; }

    // случайно меняет часть параметров
    virtual void mutate(std::mt19937 &rng, float rate, float strength) {
    }
};

#endif //MAIN_BRAIN_H
