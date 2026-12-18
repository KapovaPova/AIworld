//
// Created by Aleksandr on 12/18/2026.
//

#ifndef MAIN_RENDER_H
#define MAIN_RENDER_H

#include "world.h"

class Render {
public:
    Render(int width, int height, const char *title);

    ~Render();

    bool shouldClose() const;

    void draw(const World &world);
};

#endif //MAIN_RENDER_H
