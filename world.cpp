//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"
#include <algorithm>
#include <cmath>
#include "neural_brain.h"

World::World(const WorldConfig &cfg)
    : cfg(cfg), usedSeed(cfg.seed != 0 ? cfg.seed : std::random_device{}()) {
    std::mt19937 seeder(usedSeed);
    mutationRng.seed(seeder());
    foodRng.seed(seeder());
    brainRng.seed(seeder());

    std::uniform_real_distribution<float> dist(0.f, 1.f);
    fertility.resize(cfg.zoneCols * cfg.zoneRows);
    for (float &f: fertility) {
        float r = dist(foodRng);
        f = 0.02f + r * r;
    }
    while (static_cast<int>(foodList.size()) < cfg.maxFood) spawnFood();
}

unsigned World::seed() const {
    return usedSeed;
}

const SpeciesConfig &World::species(Kind kind) const {
    return kind == Kind::Predator ? cfg.predator : cfg.herbivore;
}

void World::spawnFood() {
    std::discrete_distribution<int> pick(fertility.begin(), fertility.end());
    int cell = pick(foodRng);
    int col = cell % cfg.zoneCols;
    int row = cell / cfg.zoneCols;
    float cellW = cfg.width / static_cast<float>(cfg.zoneCols);
    float cellH = cfg.height / static_cast<float>(cfg.zoneRows);

    std::uniform_real_distribution<float> dist(0.f, 1.f);
    Food f;
    f.x = (static_cast<float>(col) + dist(foodRng)) * cellW;
    f.y = (static_cast<float>(row) + dist(foodRng)) * cellH;
    f.energy = cfg.foodEnergy;
    foodList.push_back(f);
}

const std::vector<float> &World::zones() const {
    return fertility;
}

int World::zoneCols() const {
    return cfg.zoneCols;
}

int World::zoneRows() const {
    return cfg.zoneRows;
}

void World::growFood() {
    foodAccumulator += cfg.foodSpawnRate;
    while (foodAccumulator >= 1.f) {
        foodAccumulator -= 1.f;
        if (static_cast<int>(foodList.size()) < cfg.maxFood) spawnFood();
    }
}

WorldStats World::stats() const {
    WorldStats s;
    float energySum[2] = {0.f, 0.f};
    for (const Creature &c: creatureList) {
        SpeciesStats &sp = c.kind == Kind::Predator ? s.predator : s.herbivore;
        sp.count++;
        energySum[static_cast<int>(c.kind)] += c.energy;
        sp.maxGeneration = std::max(sp.maxGeneration, c.generation);
    }
    SpeciesStats *all[2] = {&s.herbivore, &s.predator};
    for (int k = 0; k < 2; k++) {
        if (all[k]->count > 0) all[k]->avgEnergy = energySum[k] / static_cast<float>(all[k]->count);
        all[k]->avgLifespan = lifespanAvg[k];
        all[k]->births = births[k];
        all[k]->deaths = deaths[k];
    }
    s.steps = steps;
    return s;
}

float World::rayAngle(const Creature &c, int i) const {
    if (cfg.rayCount <= 1) return c.angle;
    return c.angle - cfg.fov / 2.f + cfg.fov * i / (cfg.rayCount - 1);
}

std::vector<float> World::sense(const Creature &c) const {
    int n = cfg.rayCount;
    std::vector<float> inputs(kChannels * n + 1, 0.f);
    float reach2 = cfg.rayLength * cfg.rayLength;

    for (int i = 0; i < n; i++) {
        float dirX = std::cos(rayAngle(c, i));
        float dirY = std::sin(rayAngle(c, i));

        for (const Food &f: foodList) {
            float vx = f.x - c.x;
            float vy = f.y - c.y;
            float along = vx * dirX + vy * dirY;
            if (along < 0.f || along > cfg.rayLength) continue;
            float across = std::abs(vx * dirY - vy * dirX);
            if (across > cfg.senseRadius) continue;
            inputs[i] = std::max(inputs[i], 1.f - along / cfg.rayLength);
        }

        for (const Creature &other: creatureList) {
            if (&other == &c) continue;
            float vx = other.x - c.x;
            float vy = other.y - c.y;
            if (vx * vx + vy * vy > reach2) continue;
            float along = vx * dirX + vy * dirY;
            if (along < 0.f) continue;
            float across = std::abs(vx * dirY - vy * dirX);
            if (across > cfg.creatureRadius) continue;
            int channel = other.kind == Kind::Predator ? 2 : 1;
            float value = 1.f - along / cfg.rayLength;
            inputs[channel * n + i] = std::max(inputs[channel * n + i], value);
        }
    }
    inputs[kChannels * n] = c.energy / cfg.maxEnergy;
    return inputs;
}

int World::numRays() const {
    return cfg.rayCount;
}

float World::rayLen() const {
    return cfg.rayLength;
}

void World::hunt(Creature &c) {
    float r2 = cfg.huntRadius * cfg.huntRadius;
    for (Creature &other: creatureList) {
        if (other.kind != Kind::Herbivore || other.energy <= 0.f) continue;
        float dx = other.x - c.x;
        float dy = other.y - c.y;
        if (dx * dx + dy * dy > r2) continue;
        c.energy += other.energy * cfg.huntGain;
        other.energy = 0.f;
        break;
    }
    c.energy = std::min(c.energy, cfg.maxEnergy);
}

void World::update() {
    steps++;
    std::vector<Creature> newborns;

    for (Creature &c: creatureList) {
        if (!c.brain || c.energy <= 0.f) continue;
        c.age++;
        moveCreature(c);
        if (c.kind == Kind::Predator) hunt(c);
        else eat(c);
        tryReproduce(c, newborns);
    }

    removeDead();
    for (Creature &child: newborns) creatureList.push_back(std::move(child));
    growFood();
}

void World::moveCreature(Creature &c) {
    const SpeciesConfig &sp = species(c.kind);
    std::vector<float> out = c.brain->think(sense(c));
    float turn = out[0];
    float forward = std::max(0.f, out[1]);

    c.angle += turn * cfg.maxTurn;
    c.x += std::cos(c.angle) * forward * sp.maxSpeed;
    c.y += std::sin(c.angle) * forward * sp.maxSpeed;
    c.x = std::clamp(c.x, 0.f, cfg.width);
    c.y = std::clamp(c.y, 0.f, cfg.height);

    c.energy -= sp.baseDrain + sp.moveCost * forward;
}

void World::eat(Creature &c) {
    float r2 = cfg.eatRadius * cfg.eatRadius;
    for (size_t i = 0; i < foodList.size();) {
        float dx = foodList[i].x - c.x;
        float dy = foodList[i].y - c.y;
        if (dx * dx + dy * dy <= r2) {
            c.energy += foodList[i].energy;
            foodList[i] = foodList.back();
            foodList.pop_back();
        } else {
            i++;
        }
    }
    c.energy = std::min(c.energy, cfg.maxEnergy);
}

void World::tryReproduce(Creature &c, std::vector<Creature> &newborns) {
    if (c.energy < species(c.kind).reproduceEnergy) return;
    if (static_cast<int>(creatureList.size() + newborns.size()) >= cfg.maxCreatures) return;

    std::unique_ptr<Brain> childBrain = c.brain->clone();
    if (!childBrain) return;
    childBrain->mutate(mutationRng, cfg.mutationRate, cfg.mutationStrength);

    std::uniform_real_distribution<float> angleDist(0.f, 6.2832f);
    float a = angleDist(mutationRng);
    Creature child;
    child.x = std::clamp(c.x + std::cos(a) * cfg.spawnDistance, 0.f, cfg.width);
    child.y = std::clamp(c.y + std::sin(a) * cfg.spawnDistance, 0.f, cfg.height);
    child.angle = angleDist(mutationRng);
    child.energy = c.energy * cfg.offspringShare;
    child.id = nextId++;
    child.kind = c.kind;
    child.generation = c.generation + 1;
    child.brain = std::move(childBrain);
    c.energy -= child.energy;
    births[static_cast<int>(c.kind)]++;
    newborns.push_back(std::move(child));
}

void World::removeDead() {
    for (const Creature &c: creatureList) {
        if (c.energy > 0.f) continue;
        int k = static_cast<int>(c.kind);
        deaths[k]++;
        float age = static_cast<float>(c.age);
        if (lifespanAvg[k] <= 0.f) lifespanAvg[k] = age;
        else lifespanAvg[k] += cfg.lifespanSmoothing * (age - lifespanAvg[k]);
    }
    std::erase_if(creatureList, [](const Creature &c) { return c.energy <= 0.f; });
}

void World::spawn(float x, float y, Kind kind) {
    Creature c;
    c.x = x;
    c.y = y;
    c.id = nextId++;
    c.kind = kind;
    c.brain = std::make_unique<NeuralBrain>(kChannels * cfg.rayCount + 1, 8, 2, brainRng());
    creatureList.push_back(std::move(c));
}

float World::width() const {
    return cfg.width;
}

float World::height() const {
    return cfg.height;
}

const std::vector<Creature> &World::creatures() const {
    return creatureList;
}

const std::vector<Food> &World::foods() const {
    return foodList;
}
