#include <chrono>
#include "world.h"
#include <random>
#include "render.h"

using Clock = std::chrono::steady_clock;

const double kStep = 1.0 / 60.0;
const int kMaxStepsPerFrame = 5;
const int kSpeeds[] = {1, 2, 4, 8, 16};
const int kSpeedCount = 5;
const double kMaxModeBudget = 0.016; // сколько секунд считаем между кадрами в режиме "максимум"

int main() {
    World world(1280.f, 720.f);

    std::mt19937 rng(123);
    std::uniform_real_distribution distX(0.f, 1280.f);
    std::uniform_real_distribution distY(0.f, 720.f);
    for (int i = 0; i < 100; i++) {
        world.spawn(distX(rng), distY(rng));
    }

    Render render(1280, 720, "Evolution");

    bool paused = false;
    bool maxMode = false;
    bool showRays = false;
    int speedIdx = 0;

    auto prev = Clock::now();
    double accumulator = 0.0;

    while (!render.shouldClose()) {
        Input in = render.pollInput();
        if (in.togglePause) paused = !paused;
        if (in.toggleMax) maxMode = !maxMode;
        if (in.toggleRays) showRays = !showRays;
        if (in.faster && speedIdx < kSpeedCount - 1) speedIdx++;
        if (in.slower && speedIdx > 0) speedIdx--;

        auto now = Clock::now();
        double dt = std::chrono::duration<double>(now - prev).count();
        prev = now;

        if (maxMode) {
            accumulator = 0.0;
            if (!paused) {
                while (std::chrono::duration<double>(Clock::now() - now).count() < kMaxModeBudget) {
                    world.update();
                }
            }
        } else if (!paused) {
            int speed = kSpeeds[speedIdx];
            accumulator += dt * speed;

            int maxSteps = kMaxStepsPerFrame * speed;
            int steps = 0;
            while (accumulator >= kStep && steps < maxSteps) {
                world.update();
                accumulator -= kStep;
                steps++;
            }
            if (accumulator >= kStep) accumulator = 0.0;
        }

        SimInfo info;
        info.paused = paused;
        info.maxMode = maxMode;
        info.speed = kSpeeds[speedIdx];
        info.showRays = showRays;

        render.draw(world, info);
    }
    return 0;
}
