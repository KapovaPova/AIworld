//
// Created by Aleksandr on 12/18/2026.
//

#include "render.h"
#include "raylib.h"
#include <cmath>
#include <algorithm>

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
    in.dropPredators = IsKeyPressed(KEY_P);
    return in;
}

static void drawGraph(const std::vector<float> &history, int x, int y, int w, int h) {
    DrawRectangle(x, y, w, h, Fade(BLACK, 0.4f));
    DrawRectangleLines(x, y, w, h, GRAY);
    if (history.size() < 2) return;

    size_t count = std::min(history.size(), static_cast<size_t>(w));
    size_t start = history.size() - count;
    float maxValue = 1.f;
    for (size_t i = start; i < history.size(); i++) maxValue = std::max(maxValue, history[i]);

    float step = static_cast<float>(w) / static_cast<float>(count - 1);
    for (size_t i = 1; i < count; i++) {
        float v0 = history[start + i - 1] / maxValue;
        float v1 = history[start + i] / maxValue;
        DrawLineV({x + (i - 1) * step, y + h - v0 * h}, {x + i * step, y + h - v1 * h}, GREEN);
    }
    DrawText(std::to_string(static_cast<int>(maxValue)).c_str(), x + 4, y + 2, 12, LIGHTGRAY);
}

void Render::draw(const World &world, const SimInfo &info, const std::vector<float> &history) {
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
                int n = world.numRays();
                Color col = Fade(WHITE, 0.2f);
                if (values[i] > 0.f) col = GREEN;
                if (values[n + i] > 0.f) col = SKYBLUE;
                if (values[2 * n + i] > 0.f) col = RED;
                DrawLine(static_cast<int>(c.x), static_cast<int>(c.y),
                         static_cast<int>(c.x + std::cos(a) * world.rayLen()),
                         static_cast<int>(c.y + std::sin(a) * world.rayLen()), col);
            }
        }
        DrawCircle(static_cast<int>(c.x), static_cast<int>(c.y), 8.f, (c.kind == Kind::Predator ? RED : SKYBLUE));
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
    DrawText("Space: pause | Up/Down: speed | M: max | R: rays | P: predators", 10, GetScreenHeight() - 26, 20, LIGHTGRAY);

    const WorldStats &s = info.stats;
    int px = GetScreenWidth() - 320;
    DrawText(("Herbivores: " + std::to_string(s.herbivoreCount)).c_str(), px, 10, 20, SKYBLUE);
    DrawText(("Predators: " + std::to_string(s.predatorCount)).c_str(), px, 35, 20, RED);
    DrawText(("Avg energy: " + std::to_string(static_cast<int>(s.avgEnergy))).c_str(), px, 60, 20, RAYWHITE);
    DrawText(("Max generation: " + std::to_string(s.maxGeneration)).c_str(), px, 85, 20, RAYWHITE);
    DrawText(("Births: " + std::to_string(s.births)).c_str(), px, 110, 20, RAYWHITE);
    DrawText(("Deaths: " + std::to_string(s.deaths)).c_str(), px, 135, 20, RAYWHITE);
    DrawText(("Avg lifespan (herb): " + std::to_string(static_cast<int>(s.avgLifespan))).c_str(), px, 160, 20,
             RAYWHITE);
    drawGraph(history, px, 195, 300, 120);

    EndDrawing();
}
