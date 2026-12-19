//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_WORLD_H
#define MAIN_WORLD_H

#include <vector>
#include "creature.h"
#include "random_brain.h"

class World {
    float width_, height_;
    std::vector<Creature> creatures_;
    unsigned nextSeed = 1;

public:
    World(float width, float height);

    void update();

    void spawn(float x, float y);

    float width() const { return width_; }
    float height() const { return height_; }
    const std::vector<Creature> &creatures() const { return creatures_; }
};

#endif //MAIN_WORLD_H
