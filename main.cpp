#include "world.h"
#include "render.h"

int main() {
    World world(1280.f, 720.f);
    world.spawn(640.f, 360.f);

    Render renderer(1280, 720, "Evolution");

    while (!renderer.shouldClose()) {
        world.update();
        renderer.draw(world);
    }
    return 0;
}
