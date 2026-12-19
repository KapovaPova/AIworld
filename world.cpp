//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"
#include <algorithm>
#include <cmath>
#include "random_brain.h"

const float kMaxTurn = 0.1f;   // радиан за шаг
const float kMaxSpeed = 2.f;   // пикселей за шаг

World::World(float width, float height) : width_(width), height_(height) {
}

void World::update() {
    for (Creature &c: creatures_) {
        if (!c.brain) continue;

        std::vector<float> out = c.brain->think({});
        float turn = out[0];
        float forward = std::max(0.f, out[1]);

        c.angle += turn * kMaxTurn;
        c.x += std::cos(c.angle) * forward * kMaxSpeed;
        c.y += std::sin(c.angle) * forward * kMaxSpeed;

        c.x = std::clamp(c.x, 0.f, width_);
        c.y = std::clamp(c.y, 0.f, height_);
    }
}

void World::spawn(float x, float y) {
    Creature c;
    c.x = x;
    c.y = y;
    c.brain = std::make_unique<RandomBrain>(nextSeed++);
    creatures_.push_back(std::move(c));
}