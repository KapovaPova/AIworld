//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_BRAIN_H
#define MAIN_BRAIN_H

#include <vector>
#include <vector>

class Brain {
public:
    virtual ~Brain() = default;

    // входы (что существо чувствует) -> выходы (что решило сделать)
    virtual std::vector<float> think(const std::vector<float> &inputs) = 0;

    virtual std::unique_ptr<Brain> clone() const = 0;
};

#endif //MAIN_BRAIN_H
