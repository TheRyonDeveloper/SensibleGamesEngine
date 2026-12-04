
#include <android_native_app_glue.h>
#include <android/log.h>

#include "core/Engine.h"

#define SGE_LOG_TAG "SensibleGamesEngine"

#define SGE_LOG(...) \
    __android_log_print(ANDROID_LOG_INFO, SGE_LOG_TAG, __VA_ARGS__)

static void handleAppCommand(
    android_app* app,
    int32_t command
) {
    SGE::Engine* engine =
        static_cast<SGE::Engine*>(app->userData);

    if (engine == nullptr) {
        return;
    }

    switch (command) {

        case APP_CMD_INIT_WINDOW:
            if (app->window != nullptr) {
                SGE_LOG("Initializing engine window");
                engine->initialize(app);
            }
            break;

        case APP_CMD_TERM_WINDOW:
            SGE_LOG("Terminating engine window");
            engine->shutdown();
            break;

        case APP_CMD_GAINED_FOCUS:
            SGE_LOG("Application gained focus");
            break;

        case APP_CMD_LOST_FOCUS:
            SGE_LOG("Application lost focus");
            break;

        case APP_CMD_LOW_MEMORY:
            SGE_LOG("Low memory warning");
            break;

        default:
            break;
    }
}

static int32_t handleAppInput(
    android_app* app,
    AInputEvent* event
) {
    SGE::Engine* engine =
        static_cast<SGE::Engine*>(app->userData);

    if (engine == nullptr) {
        return 0;
    }

    return SGE::Engine::input(app, event);
}

void android_main(android_app* app) {

    // Required initialization for NativeActivity.
    app_dummy();

    SGE_LOG("Starting Sensible Games Engine");

    // Create engine instance.
    SGE::Engine engine;

    // Connect application callbacks.
    app->userData = &engine;
    app->onAppCmd = handleAppCommand;
    app->onInputEvent = handleAppInput;

    // Android application loop.
    while (app->destroyRequested == 0) {

        int events = 0;
        android_poll_source* source = nullptr;

        // Process Android events.
        while (ALooper_pollAll(
            16,
            nullptr,
            &events,
            reinterpret_cast<void**>(&source)
        ) >= 0) {

            if (source != nullptr) {
                source->process(app, source);
            }

            if (app->destroyRequested != 0) {
                break;
            }
        }

        if (app->destroyRequested != 0) {
            break;
        }

        // Update and render the game.
        engine.update();
    }

    // Release engine resources.
    engine.shutdown();

    app->userData = nullptr;

    SGE_LOG("Sensible Games Engine stopped");
}
