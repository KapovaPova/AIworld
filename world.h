//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_WORLD_H
#define MAIN_WORLD_H

#include <vector>
#include "creature.h"

class World {
    float worldWidth, worldHeight;
    float maxTurn; // радиан за шаг
    float maxSpeed; // пикселей за шаг
    std::vector<Creature> creatureList;
    unsigned nextSeed = 1;

public:
    World(float width, float height, float maxTurn = 0.1f, float maxSpeed = 2.f);

    void update();

    void spawn(float x, float y);

    float width() const;

    float height() const;

    const std::vector<Creature> &creatures() const;
};

#endif //MAIN_WORLD_H
