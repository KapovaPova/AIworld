//
// Created by Aleksandr on 12/18/2026.
//

#include "render.h"
#include "raylib.h"

Render::Render(int width, int height, const char *title) {
    InitWindow(width, height, title);
    int hz = GetMonitorRefreshRate(GetCurrentMonitor());
    SetTargetFPS(hz > 0 ? hz : 60);
}

Render::~Render() { CloseWindow(); }

bool Render::shouldClose() const { return WindowShouldClose(); }

void Render::draw(const World &world) {
    BeginDrawing();
    ClearBackground(DARKGRAY);
    for (const Creature &c: world.creatures()) {
        DrawCircle((int) c.x, (int) c.y, 8.f, SKYBLUE);
    }
    EndDrawing();
}
