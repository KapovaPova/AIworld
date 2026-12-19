//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_WORLD_H
#define MAIN_WORLD_H

#include <vector>
#include "creature.h"
#include <random>
#include "food.h"

struct WorldStats {
    int blueCount = 0;
    int redCount = 0;
    float avgEnergy = 0.f;
    unsigned maxGeneration = 0; // среди живых
    float avgLifespan = 0.f; // скользящее среднее по умершим голубым, в шагах
    unsigned long long births = 0;
    unsigned long long deaths = 0;
    unsigned long long steps = 0;
};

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
    float reproduceEnergy;
    float offspringShare;
    float mutationRate;
    float mutationStrength;
    float spawnDistance;
    int maxCreatures;
    float foodSpawnRate;
    float foodAccumulator = 0.f;
    float lifespanSmoothing;
    float lifespanAvg = 0.f;
    unsigned long long births = 0;
    unsigned long long deaths = 0;
    unsigned long long steps = 0;
    std::mt19937 mutationRng{7};
    unsigned nextId = 1;
    std::vector<Creature> creatureList;
    std::vector<Food> foodList;
    std::mt19937 foodRng{42};
    unsigned nextSeed = 1;

    void spawnFood();
    void growFood();

public:
    World(float width, float height, float maxTurn = 0.1f, float maxSpeed = 1.f,
          int maxFood = 100, float foodEnergy = 30.f, float eatRadius = 12.f,
          float baseDrain = 0.05f, float moveCost = 0.05f, float maxEnergy = 200.f,
          int rayCount = 5, float fov = 2.094f, float rayLength = 150.f, float senseRadius = 6.f,
          float reproduceEnergy = 150.f, float offspringShare = 0.5f,
          float mutationRate = 0.1f, float mutationStrength = 0.2f,
          float spawnDistance = 15.f, int maxCreatures = 1000, float foodSpawnRate = 1.f,
          float lifespanSmoothing = 0.02f);

    WorldStats stats() const;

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
