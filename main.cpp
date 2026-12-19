#include <chrono>
#include "world.h"
#include "render.h"

using Clock = std::chrono::steady_clock;

const double kStep = 1.0 / 60.0;
const int kMaxStepsPerFrame = 5;

int main() {
    World world(1280.f, 720.f);
    world.spawn(640.f, 360.f);

    Render render(1280, 720, "Evolution");

    auto prev = Clock::now();
    double accumulator = 0.0;

    while (!render.shouldClose()) {
        auto now = Clock::now();
        accumulator += std::chrono::duration<double>(now - prev).count();
        prev = now;

        int steps = 0;
        while (accumulator >= kStep && steps < kMaxStepsPerFrame) {
            world.update();
            accumulator -= kStep;
            ++steps;
        }
        if (accumulator >= kStep) accumulator = 0.0;

        render.draw(world);
    }
    return 0;
}