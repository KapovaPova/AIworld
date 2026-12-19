//
// Created by Aleksandr on 12/18/2026.
//

#include "render.h"
#include "raylib.h"
#include <cmath>
#include <algorithm>
#include <string>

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

void drawLine(const std::vector<float> &data, size_t count, float maxValue, Color color,
                     int x, int y, int w, int h) {
    size_t start = data.size() - count;
    float step = static_cast<float>(w) / static_cast<float>(count - 1);
    for (size_t i = 1; i < count; i++) {
        float v0 = data[start + i - 1] / maxValue;
        float v1 = data[start + i] / maxValue;
        DrawLineV({x + (i - 1) * step, y + h - v0 * h}, {x + i * step, y + h - v1 * h}, color);
    }
}

void drawGraph(const std::vector<float> &a, const std::vector<float> &b,
                      int x, int y, int w, int h) {
    DrawRectangle(x, y, w, h, Fade(BLACK, 0.4f));
    DrawRectangleLines(x, y, w, h, GRAY);

    size_t count = std::min(a.size(), static_cast<size_t>(w));
    if (count < 2) return;

    float maxValue = 1.f;
    for (size_t i = a.size() - count; i < a.size(); i++) maxValue = std::max(maxValue, a[i]);
    for (size_t i = b.size() - count; i < b.size(); i++) maxValue = std::max(maxValue, b[i]);

    drawLine(a, count, maxValue, SKYBLUE, x, y, w, h);
    drawLine(b, count, maxValue, RED, x, y, w, h);
    DrawText(std::to_string(static_cast<int>(maxValue)).c_str(), x + 4, y + 2, 20, LIGHTGRAY);
}

void drawSpeciesPanel(const char *name, const SpeciesStats &s, Color color, int x, int y) {
    DrawText((std::string(name) + ": " + std::to_string(s.count)).c_str(), x, y, 20, color);
    DrawText(("Energy: " + std::to_string(static_cast<int>(s.avgEnergy))).c_str(), x, y + 25, 20, RAYWHITE);
    DrawText(("Generation: " + std::to_string(s.maxGeneration)).c_str(), x, y + 50, 20, RAYWHITE);
    DrawText(("Born/Died: " + std::to_string(s.births) + "/" + std::to_string(s.deaths)).c_str(),
             x, y + 75, 20, RAYWHITE);
    DrawText(("Lifespan: " + std::to_string(static_cast<int>(s.avgLifespan))).c_str(), x, y + 100, 20, RAYWHITE);
}

void Render::draw(const World &world, const SimInfo &info, const History &history) {
    BeginDrawing();
    ClearBackground(DARKGRAY);

    const std::vector<float> &zones = world.zones();
    float maxFertility = *std::max_element(zones.begin(), zones.end());
    int cols = world.zoneCols();
    int rows = world.zoneRows();
    float cellW = world.width() / static_cast<float>(cols);
    float cellH = world.height() / static_cast<float>(rows);
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            float t = zones[r * cols + c] / maxFertility;
            DrawRectangle(static_cast<int>(c * cellW), static_cast<int>(r * cellH),
                          static_cast<int>(cellW) + 1, static_cast<int>(cellH) + 1,
                          Fade(DARKGREEN, 0.1f + 0.6f * t));
        }
    }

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
    DrawText(("Seed: " + std::to_string(world.seed())).c_str(), 10, 85, 20, RAYWHITE);
    DrawText("Space: pause | Up/Down: speed | M: max | R: rays | P: predators", 10, GetScreenHeight() - 26, 20, LIGHTGRAY);

    const WorldStats &s = info.stats;
    int px = GetScreenWidth() - 320;
    drawSpeciesPanel("Herbivores", s.herbivore, SKYBLUE, px, 10);
    drawSpeciesPanel("Predators", s.predator, RED, px, 145);
    DrawText("Population", px, 280, 20, RAYWHITE);
    drawGraph(history.herbivoreCount, history.predatorCount, px, 305, 300, 100);
    DrawText("Lifespan", px, 415, 20, RAYWHITE);
    drawGraph(history.herbivoreLifespan, history.predatorLifespan, px, 440, 300, 100);

    EndDrawing();
}
