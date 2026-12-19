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
    int rayCount;
    float fov;
    float rayLength;
    float senseRadius;
    float reproduceThreshold;
    float reproduceCost;
    float childEnergy;
    int maxCreatures;
    unsigned nextId = 1;
    std::vector<Creature> creatureList;
    std::vector<Food> foodList;
    std::mt19937 foodRng{42};
    unsigned nextSeed = 1;

    void refillFood();

public:
    World(float width, float height, float maxTurn = 0.1f, float maxSpeed = 1.f,
          int maxFood = 50, float foodEnergy = 30.f, float eatRadius = 12.f,
          float baseDrain = 0.05f, float moveCost = 0.05f, float maxEnergy = 200.f,
          int rayCount = 10, float fov = 2.094f, float rayLength = 150.f, float senseRadius = 10.f,
          float reproduceThreshold = 150.f, float reproduceCost = 60.f, float childEnergy = 50.f,
          int maxCreatures = 200);

    float rayAngle(const Creature &c, int i) const;

    std::vector<float> sense(const Creature &c) const;

    int numRays() const;

    float rayLen() const;

    void update();

    void spawn(float x, float y);

    float width() const;

    float height() const;

    const std::vector<Creature> &creatures() const;

    const std::vector<Food> &foods() const;
};

#endif //MAIN_WORLD_H
