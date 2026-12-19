//
// Created by Aleksandr on 12/18/2026.
//

#include "render.h"
#include "raylib.h"
#include <cmath>

Render::Render(int width, int height, const char *title) {
    InitWindow(width, height, title);
    int hz = GetMonitorRefreshRate(GetCurrentMonitor());
    SetTargetFPS(hz > 0 ? hz : 60);
}

Render::~Render() {
    CloseWindow();
}

bool Render::shouldClose() const {
    return WindowShouldClose();
}

Input Render::pollInput() const {
    Input in;
    in.togglePause = IsKeyPressed(KEY_SPACE);
    in.faster = IsKeyPressed(KEY_UP);
    in.slower = IsKeyPressed(KEY_DOWN);
    in.toggleMax = IsKeyPressed(KEY_M);
    in.toggleRays = IsKeyPressed(KEY_R);
    return in;
}

void Render::draw(const World &world, const SimInfo &info) {
    BeginDrawing();
    ClearBackground(DARKGRAY);

    for (const Food &f: world.foods()) {
        DrawCircle(static_cast<int>(f.x), static_cast<int>(f.y), 4.f, GREEN);
    }

    for (const Creature &c: world.creatures()) {
        if (info.showRays) {
            std::vector<float> values = world.sense(c);
            for (int i = 0; i < world.numRays(); i++) {
                float a = world.rayAngle(c, i);
                Color col = values[i] > 0.f ? YELLOW : Fade(WHITE, 0.2f);
                DrawLine(static_cast<int>(c.x), static_cast<int>(c.y),
                         static_cast<int>(c.x + std::cos(a) * world.rayLen()),
                         static_cast<int>(c.y + std::sin(a) * world.rayLen()), col);
            }
        }
        DrawCircle(static_cast<int>(c.x), static_cast<int>(c.y), 8.f, (c.kind == 1 ? ORANGE : SKYBLUE));
        DrawLine(static_cast<int>(c.x), static_cast<int>(c.y),
                 static_cast<int>(c.x + std::cos(c.angle) * 14.f),
                 static_cast<int>(c.y + std::sin(c.angle) * 14.f), WHITE);
    }

    std::string mode;
    if (info.paused) mode = "PAUSED";
    else if (info.maxMode) mode = "MAX";
    else mode = "x" + std::to_string(info.speed);

    DrawText(("Speed: " + mode).c_str(), 10, 10, 20, RAYWHITE);
    DrawText(("FPS: " + std::to_string(GetFPS())).c_str(), 10, 35, 20, RAYWHITE);
    DrawText(("Creatures: " + std::to_string(world.creatures().size())).c_str(), 10, 60, 20, RAYWHITE);

    int line = 0;
    for (const Creature &c: world.creatures()) {
        std::string text = "Creature " + std::to_string(c.id) + ": " + std::to_string(static_cast<int>(c.energy));
        DrawText(text.c_str(), 10, 90 + line * 20, 10, LIGHTGRAY);
        line++;
        if (line == 30) break;
    }

    DrawText("Space: pause | Up/Down: speed | M: max | R: rays", 10, GetScreenHeight() - 26, 20, LIGHTGRAY);

    EndDrawing();
}
