#pragma once

#include <android_native_app_glue.h>
#include "../graphics/Renderer.h"
#include "../world/World.h"

namespace SGE {

class Engine {
public:
    void initialize(android_app* app);
    void update();
    void shutdown();

    static int32_t input(
        android_app* app,
        AInputEvent* event
    );

    static void command(
        android_app* app,
        int32_t cmd
    );

private:
    Renderer renderer;
    World world;

    bool initialized = false;
};

}
