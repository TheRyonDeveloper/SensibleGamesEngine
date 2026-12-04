#include <android/log.h>

#define LOG_TAG "SGE"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

namespace sge {

class Engine {
public:
    Engine() : m_Running(false) {
        LOGI("SGE Engine created");
    }

    ~Engine() {
        Stop();
        LOGI("SGE Engine destroyed");
    }

    void Start() {
        if (m_Running) return;
        m_Running = true;
        LOGI("SGE Engine started");
    }

    void Stop() {
        if (!m_Running) return;
        m_Running = false;
        LOGI("SGE Engine stopped");
    }

    bool IsRunning() const {
        return m_Running;
    }

private:
    bool m_Running;
};

} // namespace sge
