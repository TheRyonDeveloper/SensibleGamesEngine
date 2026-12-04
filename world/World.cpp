#include "World.h"
#include <algorithm>

namespace SGE {

void World::initialize() {
    playerX = 0;
    playerZ = 0;
}

void World::update() {
    playerX = std::clamp(playerX,-10.0f,10.0f);
    playerZ = std::clamp(playerZ,-20.0f,5.0f);
}

void World::render(Renderer& renderer) {
    Mat4 projection=perspective(
        1.05f,1.6f,0.1f,100.0f
    );

    Mat4 view=lookAt(
        playerX,4.5f,playerZ+9.0f,
        playerX,0.8f,playerZ
    );

    Mat4 vp=multiply(projection,view);

    // Ground
    renderer.drawCube(
        vp,0,-0.25f,-10,
        30,0.25f,35,
        0.25f,0.42f,0.27f
    );

    // Main road
    renderer.drawCube(
        vp,0,0.02f,-10,
        2.2f,0.03f,35,
        0.17f,0.17f,0.19f
    );

    // Road markings
    for(int i=0;i<10;i++) {
        renderer.drawCube(
            vp,0,0.06f,-30+i*5,
            0.07f,0.01f,1.0f,
            0.95f,0.90f,0.65f
        );
    }

    // Buildings on both sides
    for(int i=0;i<8;i++) {
        float z=-30+i*6.0f;
        float h=2.5f+(i%3)*1.5f;

        renderer.drawCube(
            vp,-5,h,z,
            1.7f,h,2.0f,
            0.56f,0.61f,0.68f
        );

        renderer.drawCube(
            vp,5,h,z,
            1.7f,h,2.0f,
            0.65f,0.66f,0.70f
        );
    }

    // Player body
    renderer.drawCube(
        vp,playerX,0.85f,playerZ,
        0.35f,0.85f,0.25f,
        0.12f,0.25f,0.78f
    );

    // Player head
    renderer.drawCube(
        vp,playerX,1.95f,playerZ,
        0.25f,0.25f,0.25f,
        0.80f,0.65f,0.48f
    );
}

int32_t World::handleInput(AInputEvent* event) {
    if(AInputEvent_getType(event)!=AINPUT_EVENT_TYPE_MOTION)
        return 0;

    int action=AMotionEvent_getAction(event)
               & AMOTION_EVENT_ACTION_MASK;

    float x=AMotionEvent_getX(event,0);
    float y=AMotionEvent_getY(event,0);

    if(action==AMOTION_EVENT_ACTION_DOWN) {
        touching=true;
        lastX=x;
        lastY=y;
        return 1;
    }

    if(action==AMOTION_EVENT_ACTION_MOVE && touching) {
        playerX+=(x-lastX)*0.018f;
        playerZ+=(y-lastY)*0.018f;

        lastX=x;
        lastY=y;

        return 1;
    }

    if(action==AMOTION_EVENT_ACTION_UP ||
       action==AMOTION_EVENT_ACTION_CANCEL) {
        touching=false;
        return 1;
    }

    return 0;
}

}
