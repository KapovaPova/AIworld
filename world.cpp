//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"
#include <algorithm>
#include <cmath>
#include "neural_brain.h"

World::World(const WorldConfig &cfg) : cfg(cfg) {
    while (static_cast<int>(foodList.size()) < cfg.maxFood) spawnFood();
}

const SpeciesConfig &World::species(Kind kind) const {
    return kind == Kind::Predator ? cfg.predator : cfg.herbivore;
}

void World::spawnFood() {
    std::uniform_real_distribution<float> distX(0.f, cfg.width);
    std::uniform_real_distribution<float> distY(0.f, cfg.height);
    Food f;
    f.x = distX(foodRng);
    f.y = distY(foodRng);
    f.energy = cfg.foodEnergy;
    foodList.push_back(f);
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
    float energySum = 0.f;
    for (const Creature &c: creatureList) {
        if (c.kind == Kind::Predator) s.predatorCount++;
        else s.herbivoreCount++;
        energySum += c.energy;
        s.maxGeneration = std::max(s.maxGeneration, c.generation);
    }
    if (!creatureList.empty()) s.avgEnergy = energySum / static_cast<float>(creatureList.size());
    s.avgLifespan = lifespanAvg;
    s.births = births;
    s.deaths = deaths;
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
    births++;
    newborns.push_back(std::move(child));
}

void World::removeDead() {
    for (const Creature &c: creatureList) {
        if (c.energy > 0.f) continue;
        deaths++;
        if (c.kind == Kind::Herbivore) {
            float age = static_cast<float>(c.age);
            if (lifespanAvg <= 0.f) lifespanAvg = age;
            else lifespanAvg += cfg.lifespanSmoothing * (age - lifespanAvg);
        }
    }
    std::erase_if(creatureList, [](const Creature &c) { return c.energy <= 0.f; });
}

void World::spawn(float x, float y, Kind kind) {
    Creature c;
    c.x = x;
    c.y = y;
    c.id = nextId++;
    c.kind = kind;
    c.brain = std::make_unique<NeuralBrain>(kChannels * cfg.rayCount + 1, 8, 2, nextSeed++);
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
