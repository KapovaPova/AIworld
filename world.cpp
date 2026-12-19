//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"
#include <algorithm>
#include <cmath>
#include "random_brain.h"

World::World(float width, float height, float maxTurn, float maxSpeed)
    : worldWidth(width), worldHeight(height), maxTurn(maxTurn), maxSpeed(maxSpeed) {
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
    }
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
