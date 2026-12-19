//
// Created by Aleksandr on 12/19/2026.
//

#ifndef MAIN_WORLD_CONFIG_H
#define MAIN_WORLD_CONFIG_H

struct SpeciesConfig {
    float maxSpeed = 1.f;
    float baseDrain = 0.05f;
    float moveCost = 0.05f;
    float reproduceEnergy = 150.f;
};

struct WorldConfig {
    unsigned seed = 0; // 0 = случайный при каждом запуске

    float width = 1280.f;
    float height = 720.f;

    int zoneCols = 8;
    int zoneRows = 5;

    float maxTurn = 0.1f;      // радиан за шаг
    float maxEnergy = 200.f;

    int maxFood = 200;
    float foodEnergy = 30.f;
    float foodSpawnRate = 1.f; // штук за шаг
    float eatRadius = 12.f;
    float huntRadius = 12.f;
    float huntGain = 0.6f; // какую долю энергии жертвы получает хищник
    int predatorDropCount = 30;

    int rayCount = 5;
    float fov = 2.094f;
    float rayLength = 150.f;
    float senseRadius = 6.f;
    float creatureRadius = 8.f; // луч "видит" существо, если проходит в этом радиусе от центра

    float offspringShare = 0.5f;
    float mutationRate = 0.1f;
    float mutationStrength = 0.2f;
    float spawnDistance = 15.f;
    int maxCreatures = 1000;

    float lifespanSmoothing = 0.02f;

    SpeciesConfig herbivore;
    SpeciesConfig predator;
};

#endif //MAIN_WORLD_CONFIG_H
