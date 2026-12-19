//
// Created by Aleksandr on 12/18/2026.
//

#include "world.h"

World::World(float width, float height) : width_(width), height_(height) {
}

void World::update() {
    // пока пусто
}

void World::spawn(float x, float y) {
    Creature c;
    c.x = x;
    c.y = y;
    c.brain = std::make_unique<RandomBrain>(nextSeed++);
    creatures_.push_back(std::move(c));
}