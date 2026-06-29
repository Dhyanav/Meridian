#include "utils/Timer.h"

namespace meridian {

void Timer::start() noexcept {
    m_start   = Clock::now();
    m_running = true;
}

void Timer::stop() noexcept {
    m_end     = Clock::now();
    m_running = false;
}

double Timer::elapsedMs() const noexcept {
    const TimePoint end = m_running ? Clock::now() : m_end;
    return std::chrono::duration<double, std::milli>(end - m_start).count();
}

double Timer::elapsedSeconds() const noexcept {
    return elapsedMs() / 1000.0;
}

} // namespace meridian
