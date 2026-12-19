//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_CREATURE_H
#define MAIN_CREATURE_H

#include <memory>
#include "brain.h"

enum class Kind { Herbivore, Predator };

struct Creature {
    float x = 0.f, y = 0.f;
    float angle = 0.f;
    float energy = 100.f;
    unsigned id = 0;
    Kind kind = Kind::Herbivore;
    unsigned age = 0;
    unsigned generation = 0;
    std::unique_ptr<Brain> brain;
};

#endif //MAIN_CREATURE_H
