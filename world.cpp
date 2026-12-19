//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"
#include <algorithm>
#include <cmath>
#include "random_brain.h"
#include "seeker_brain.h"
#include "neural_brain.h"

World::World(float width, float height, float maxTurn, float maxSpeed,
             int maxFood, float foodEnergy, float eatRadius,
             float baseDrain, float moveCost, float maxEnergy,
             int rayCount, float fov, float rayLength, float senseRadius,
             float reproduceEnergy, float offspringShare,
             float mutationRate, float mutationStrength,
             float spawnDistance, int maxCreatures, float foodSpawnRate, float lifespanSmoothing)
    : worldWidth(width), worldHeight(height), maxTurn(maxTurn), maxSpeed(maxSpeed),
      maxFood(maxFood), foodEnergy(foodEnergy), eatRadius(eatRadius),
      baseDrain(baseDrain), moveCost(moveCost), maxEnergy(maxEnergy),
      rayCount(rayCount), fov(fov), rayLength(rayLength), senseRadius(senseRadius),
      reproduceEnergy(reproduceEnergy), offspringShare(offspringShare),
      mutationRate(mutationRate), mutationStrength(mutationStrength),
      spawnDistance(spawnDistance), maxCreatures(maxCreatures), foodSpawnRate(foodSpawnRate),
      lifespanSmoothing(lifespanSmoothing) {
    refillFood();
}

WorldStats World::stats() const {
    WorldStats s;
    float energySum = 0.f;
    for (const Creature &c: creatureList) {
        if (c.kind == 1) s.orangeCount++;
        else s.blueCount++;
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

void World::growFood() {
    foodAccumulator += foodSpawnRate;
    std::uniform_real_distribution<float> distX(0.f, worldWidth);
    std::uniform_real_distribution<float> distY(0.f, worldHeight);
    while (foodAccumulator >= 1.f) {
        foodAccumulator -= 1.f;
        if (static_cast<int>(foodList.size()) >= maxFood) continue;
        Food f;
        f.x = distX(foodRng);
        f.y = distY(foodRng);
        f.energy = foodEnergy;
        foodList.push_back(f);
    }
}

float World::rayAngle(const Creature &c, int i) const {
    if (rayCount <= 1) return c.angle;
    return c.angle - fov / 2.f + fov * i / (rayCount - 1);
}

std::vector<float> World::sense(const Creature &c) const {
    std::vector<float> inputs(rayCount + 1, 0.f);
    for (int i = 0; i < rayCount; i++) {
        float dirX = std::cos(rayAngle(c, i));
        float dirY = std::sin(rayAngle(c, i));
        for (const Food &f: foodList) {
            float vx = f.x - c.x;
            float vy = f.y - c.y;
            float along = vx * dirX + vy * dirY;
            if (along < 0.f || along > rayLength) continue;
            float across = std::abs(vx * dirY - vy * dirX);
            if (across > senseRadius) continue;
            inputs[i] = std::max(inputs[i], 1.f - along / rayLength);
        }
    }
    inputs[rayCount] = c.energy / maxEnergy;
    return inputs;
}

int World::numRays() const {
    return rayCount;
}

float World::rayLen() const {
    return rayLength;
}

void World::refillFood() {
    std::uniform_real_distribution<float> distX(0.f, worldWidth);
    std::uniform_real_distribution<float> distY(0.f, worldHeight);
    while (static_cast<int>(foodList.size()) < maxFood) {
        Food f;
        f.x = distX(foodRng);
        f.y = distY(foodRng);
        f.energy = foodEnergy;
        foodList.push_back(f);
    }
}

void World::update() {
    steps++;

    std::vector<Creature> newborns;
    std::uniform_real_distribution<float> angleDist(0.f, 6.2832f);

    for (Creature &c: creatureList) {
        if (!c.brain) continue;
        c.age++;

        std::vector<float> out = c.brain->think(sense(c));
        float turn = out[0];
        float forward = std::max(0.f, out[1]);

        c.angle += turn * maxTurn;
        c.x += std::cos(c.angle) * forward * maxSpeed;
        c.y += std::sin(c.angle) * forward * maxSpeed;

        c.x = std::clamp(c.x, 0.f, worldWidth);
        c.y = std::clamp(c.y, 0.f, worldHeight);

        c.energy -= baseDrain + moveCost * forward;

        for (size_t i = 0; i < foodList.size();) {
            float dx = foodList[i].x - c.x;
            float dy = foodList[i].y - c.y;
            if (dx * dx + dy * dy <= eatRadius * eatRadius) {
                c.energy += foodList[i].energy;
                foodList[i] = foodList.back();
                foodList.pop_back();
            } else {
                i++;
            }
        }

        c.energy = std::min(c.energy, maxEnergy);

        if (c.energy >= reproduceEnergy &&
            static_cast<int>(creatureList.size() + newborns.size()) < maxCreatures) {
            std::unique_ptr<Brain> childBrain = c.brain->clone();
            if (childBrain) {
                childBrain->mutate(mutationRng, mutationRate, mutationStrength);
                float a = angleDist(mutationRng);
                Creature child;
                child.x = std::clamp(c.x + std::cos(a) * spawnDistance, 0.f, worldWidth);
                child.y = std::clamp(c.y + std::sin(a) * spawnDistance, 0.f, worldHeight);
                child.angle = angleDist(mutationRng);
                child.energy = c.energy * offspringShare;
                child.id = nextId++;
                child.kind = c.kind;
                child.generation = c.generation + 1;
                births++;
                child.brain = std::move(childBrain);
                c.energy -= child.energy;
                newborns.push_back(std::move(child));
            }
        }
    }

    for (const Creature &c: creatureList) {
        if (c.energy > 0.f) continue;
        deaths++;
        if (c.kind == 0) {
            float age = static_cast<float>(c.age);
            if (lifespanAvg <= 0.f) lifespanAvg = age;
            else lifespanAvg += lifespanSmoothing * (age - lifespanAvg);
        }
    }

    std::erase_if(creatureList, [](const Creature &c) { return c.energy <= 0.f; });
    for (Creature &child: newborns) creatureList.push_back(std::move(child));

    growFood();
}

void World::spawn(float x, float y) {
    Creature c;
    c.x = x;
    c.y = y;
    c.id = nextId++;
    if (c.id % 2 == 0) {
        c.kind = 1;
        c.brain = std::make_unique<SeekerBrain>();
    } else {
        c.kind = 0;
        c.brain = std::make_unique<NeuralBrain>(rayCount + 1, 8, 2, nextSeed++);
    }
    creatureList.push_back(std::move(c));
}

float World::width() const {
    return worldWidth;
}

float World::height() const {
    return worldHeight;
}

const std::vector<Creature> &World::creatures() const {
    return creatureList;
}

const std::vector<Food> &World::foods() const {
    return foodList;
}
