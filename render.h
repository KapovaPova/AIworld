//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_RENDER_H
#define MAIN_RENDER_H

#include "world.h"

struct Input {
    bool togglePause = false;
    bool faster = false;
    bool slower = false;
    bool toggleMax = false;
    bool toggleRays = false;
    bool dropPredators = false;
};

struct History {
    std::vector<float> herbivoreCount;
    std::vector<float> predatorCount;
    std::vector<float> herbivoreLifespan;
    std::vector<float> predatorLifespan;
};

struct SimInfo {
    bool paused = false;
    bool maxMode = false;
    bool showRays = false;
    int speed = 1;
    WorldStats stats;
};

class Render {
public:
    Render(int width, int height, const char *title);

    ~Render();

    bool shouldClose() const;

    Input pollInput() const;

    void draw(const World &world, const SimInfo &info, const History &history);
};

#endif //MAIN_RENDER_H
