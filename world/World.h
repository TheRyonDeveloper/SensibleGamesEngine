#pragma once

#include "../graphics/Renderer.h"
#include <android/input.h>

namespace SGE {

class World {
public:
    void initialize();
    void update();
    void render(Renderer& renderer);

    int32_t handleInput(AInputEvent* event);

private:
    float playerX = 0;
    float playerZ = 0;

    float lastX = 0;
    float lastY = 0;

    bool touching = false;
};

}
