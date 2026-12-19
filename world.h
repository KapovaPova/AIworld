//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_WORLD_H
#define MAIN_WORLD_H

#include <vector>
#include "creature.h"
#include <random>
#include "food.h"

class World {
    float worldWidth, worldHeight;
    float maxTurn;
    float maxSpeed;
    int maxFood;
    float foodEnergy;
    float eatRadius;
    float baseDrain;
    float moveCost;
    float maxEnergy;
    std::vector<Creature> creatureList;
    std::vector<Food> foodList;
    std::mt19937 foodRng{42};
    unsigned nextSeed = 1;

    void refillFood();

public:
    World(float width, float height, float maxTurn = 0.1f, float maxSpeed = 2.f,
      int maxFood = 50, float foodEnergy = 30.f, float eatRadius = 12.f,
      float baseDrain = 0.05f, float moveCost = 0.05f, float maxEnergy = 200.f);

    void update();

    void spawn(float x, float y);

    float width() const;

    float height() const;

    const std::vector<Creature> &creatures() const;

    const std::vector<Food> &foods() const;
};

#endif //MAIN_WORLD_H
