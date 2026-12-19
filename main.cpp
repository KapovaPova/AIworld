#include <chrono>
#include "world.h"
#include <random>
#include "render.h"
#include <vector>

using Clock = std::chrono::steady_clock;

const double kStep = 1.0 / 60.0;
const int kMaxStepsPerFrame = 5;
const int kSpeeds[] = {1, 2, 4, 8, 16};
const int kSpeedCount = 5;
const double kMaxModeBudget = 0.016; // сколько секунд считаем между кадрами в режиме "максимум"
const unsigned long long kSampleSteps = 300; // точка графика раз в 5 секунд симуляции

int main() {
    WorldConfig config;
    config.predator.reproduceEnergy = 185.f;
    World world(config);

    std::mt19937 rng(world.seed() + 1);
    std::uniform_real_distribution<float> distX(0.f, world.width());
    std::uniform_real_distribution<float> distY(0.f, world.height());
    for (int i = 0; i < 100; i++) {
        world.spawn(distX(rng), distY(rng), Kind::Herbivore);
    }

    Render render(static_cast<int>(world.width()), static_cast<int>(world.height()), "Evolution");

    History history;
    unsigned long long lastSample = 0;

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
        if (in.dropPredators) {
            for (int i = 0; i < config.predatorDropCount; i++) {
                world.spawn(distX(rng), distY(rng), Kind::Predator);
            }
        }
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

        WorldStats st = world.stats();
        while (lastSample < st.steps / kSampleSteps) {
            lastSample++;
            history.herbivoreCount.push_back(static_cast<float>(st.herbivore.count));
            history.predatorCount.push_back(static_cast<float>(st.predator.count));
            history.herbivoreLifespan.push_back(st.herbivore.avgLifespan);
            history.predatorLifespan.push_back(st.predator.avgLifespan);
        }

        SimInfo info;
        info.paused = paused;
        info.maxMode = maxMode;
        info.speed = kSpeeds[speedIdx];
        info.showRays = showRays;
        info.stats = st;

        render.draw(world, info, history);
    }
    return 0;
}
