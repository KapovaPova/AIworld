//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"
#include <algorithm>
#include <cmath>
#include "random_brain.h"

World::World(float width, float height, float maxTurn, float maxSpeed,
             int maxFood, float foodEnergy, float eatRadius,
             float baseDrain, float moveCost, float maxEnergy)
    : worldWidth(width), worldHeight(height), maxTurn(maxTurn), maxSpeed(maxSpeed),
      maxFood(maxFood), foodEnergy(foodEnergy), eatRadius(eatRadius),
      baseDrain(baseDrain), moveCost(moveCost), maxEnergy(maxEnergy) {
    refillFood();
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
    for (Creature &c: creatureList) {
        if (!c.brain) continue;

        std::vector<float> out = c.brain->think({});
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
    }

    std::erase_if(creatureList, [](const Creature &c) { return c.energy <= 0.f; });

    refillFood();
}

void World::spawn(float x, float y) {
    Creature c;
    c.x = x;
    c.y = y;
    c.brain = std::make_unique<RandomBrain>(nextSeed++);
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
