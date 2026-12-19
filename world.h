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

struct SpeciesStats {
    int count = 0;
    float avgEnergy = 0.f;
    unsigned maxGeneration = 0; // среди живых
    float avgLifespan = 0.f; // скользящее среднее по умершим, в шагах
    unsigned long long births = 0;
    unsigned long long deaths = 0;
};

struct WorldStats {
    SpeciesStats herbivore;
    SpeciesStats predator;
    unsigned long long steps = 0;
};

class World {
    WorldConfig cfg;
    unsigned usedSeed;
    float foodAccumulator = 0.f;
    float lifespanAvg[2] = {0.f, 0.f};
    const int kChannels = 3; // еда, травоядные, хищники
    unsigned long long births[2] = {0, 0};
    unsigned long long deaths[2] = {0, 0};
    unsigned long long steps = 0;
    unsigned nextId = 1;
    unsigned nextSeed = 1;
    std::mt19937 mutationRng;
    std::mt19937 foodRng;
    std::mt19937 brainRng;
    std::vector<Creature> creatureList;
    std::vector<Food> foodList;
    std::vector<float> fertility;

    void spawnFood();

    void growFood();

    void moveCreature(Creature &c);

    void eat(Creature &c);

    void tryReproduce(Creature &c, std::vector<Creature> &newborns);

    void removeDead();

    const SpeciesConfig &species(Kind kind) const;

    void hunt(Creature &c);

public:
    World(const WorldConfig &cfg);

    unsigned seed() const;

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

    const std::vector<float> &zones() const;

    int zoneCols() const;

    int zoneRows() const;
};

#endif //MAIN_WORLD_H
