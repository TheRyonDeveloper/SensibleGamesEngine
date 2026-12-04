#include "Engine.h"
#include <android/log.h>

#define LOG_TAG "SGE"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

namespace sge {

Engine::Engine() : m_Running(false) {
    LOGI("SGE Engine created");
}

Engine::~Engine() {
    Stop();
    LOGI("SGE Engine destroyed");
}

void Engine::Start() {
    if (m_Running) return;
    m_Running = true;
    LOGI("SGE Engine started");
}

void Engine::Stop() {
    if (!m_Running) return;
    m_Running = false;
    LOGI("SGE Engine stopped");
}

bool Engine::IsRunning() const {
    return m_Running;
}

} // namespace sge
