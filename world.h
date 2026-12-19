//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_WORLD_H
#define MAIN_WORLD_H

#include <vector>
#include "creature.h"
#include <random>
#include "food.h"
#include "world_config.h"

struct WorldStats {
    int herbivoreCount = 0;
    int predatorCount = 0;
    float avgEnergy = 0.f;
    unsigned maxGeneration = 0; // среди живых
    float avgLifespan = 0.f; // скользящее среднее по умершим голубым, в шагах
    unsigned long long births = 0;
    unsigned long long deaths = 0;
    unsigned long long steps = 0;
};
class World {
    WorldConfig cfg;
    float foodAccumulator = 0.f;
    float lifespanAvg = 0.f;
    const int kChannels = 3; // еда, травоядные, хищники
    unsigned long long births = 0;
    unsigned long long deaths = 0;
    unsigned long long steps = 0;
    unsigned nextId = 1;
    unsigned nextSeed = 1;
    std::mt19937 mutationRng{7};
    std::mt19937 foodRng{42};
    std::vector<Creature> creatureList;
    std::vector<Food> foodList;

    void spawnFood();
    void growFood();
    void moveCreature(Creature &c);
    void eat(Creature &c);
    void tryReproduce(Creature &c, std::vector<Creature> &newborns);
    void removeDead();
    const SpeciesConfig &species(Kind kind) const;
    void hunt(Creature &c);

public:
    explicit World(const WorldConfig &cfg);

    WorldStats stats() const;

    float rayAngle(const Creature &c, int i) const;

    std::vector<float> sense(const Creature &c) const;

    int numRays() const;

    float rayLen() const;

    void update();

    void spawn(float x, float y, Kind kind);

    float width() const;

    float height() const;

    const std::vector<Creature> &creatures() const;

    const std::vector<Food> &foods() const;
};

#endif //MAIN_WORLD_H
