#include "Engine.h"

namespace SGE {

void Engine::initialize(android_app* app) {
    if (!app->window) return;

    if (renderer.initialize(app->window)) {
        world.initialize();
        initialized = true;
    }
}

void Engine::update() {
    if (!initialized) return;

    world.update();
    renderer.beginFrame();
    world.render(renderer);
    renderer.endFrame();
}

void Engine::shutdown() {
    if (!initialized) return;

    renderer.shutdown();
    initialized = false;
}

int32_t Engine::input(
    android_app* app,
    AInputEvent* event
) {
    Engine* engine =
        static_cast<Engine*>(app->userData);

    if (!engine) return 0;

    return engine->world.handleInput(event);
}

void Engine::command(
    android_app* app,
    int32_t cmd
) {
    Engine* engine =
        static_cast<Engine*>(app->userData);

    if (!engine) return;

    if (cmd == APP_CMD_INIT_WINDOW) {
        engine->initialize(app);
    }

    if (cmd == APP_CMD_TERM_WINDOW) {
        engine->shutdown();
    }
}

}
