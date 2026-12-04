#pragma once

namespace sge {

class Engine {
public:
    Engine();
    ~Engine();

    void Start();
    void Stop();
    bool IsRunning() const;

private:
    bool m_Running;
};

} // namespace sge
