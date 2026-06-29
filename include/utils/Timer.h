#pragma once

#include <chrono>

namespace meridian {

/// High-resolution wall-clock timer.
///
/// Typical usage:
/// @code
///   Timer t;
///   t.start();
///   doWork();
///   t.stop();
///   double ms = t.elapsedMs();
/// @endcode
///
/// Or with the static helper:
/// @code
///   double ms = Timer::measure([]{ doWork(); });
/// @endcode
class Timer {
public:
    using Clock     = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;

    void start() noexcept;
    void stop()  noexcept;

    /// Elapsed time in milliseconds.  May be called while the timer is still
    /// running to obtain a live reading.
    [[nodiscard]] double elapsedMs()      const noexcept;

    /// Elapsed time in seconds.
    [[nodiscard]] double elapsedSeconds() const noexcept;

    /// Time a zero-argument callable and return elapsed milliseconds.
    template<typename Fn>
    static double measure(Fn&& fn) {
        Timer t;
        t.start();
        fn();
        t.stop();
        return t.elapsedMs();
    }

private:
    TimePoint m_start{};
    TimePoint m_end{};
    bool      m_running{false};
};

} // namespace meridian
