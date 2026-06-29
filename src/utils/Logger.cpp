#include "utils/Logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace meridian {

Logger& Logger::instance() {
    static Logger inst;   // C++11: initialised exactly once, thread-safe.
    return inst;
}

void Logger::setLevel(LogLevel level) noexcept {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_level = level;
}

void Logger::setLogFile(const std::string& path) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_logFile.open(path, std::ios::app);
    if (!m_logFile.is_open()) {
        throw std::runtime_error("Logger: cannot open log file: " + path);
    }
}

void Logger::enableConsole(bool enable) noexcept {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_consoleEnabled = enable;
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < m_level) return;

    std::lock_guard<std::mutex> lk(m_mutex);

    const std::string entry =
        "[" + timestamp() + "] [" + levelStr(level) + "] " + message;

    if (m_consoleEnabled) {
        // Errors and fatals go to stderr; everything else to stdout.
        if (level >= LogLevel::ERROR) {
            std::cerr << entry << '\n';
        } else {
            std::cout << entry << '\n';
        }
    }

    if (m_logFile.is_open()) {
        m_logFile << entry << '\n';
        m_logFile.flush();
    }
}

void Logger::debug(const std::string& msg) { log(LogLevel::DEBUG, msg); }
void Logger::info (const std::string& msg) { log(LogLevel::INFO,  msg); }
void Logger::warn (const std::string& msg) { log(LogLevel::WARN,  msg); }
void Logger::error(const std::string& msg) { log(LogLevel::ERROR, msg); }
void Logger::fatal(const std::string& msg) { log(LogLevel::FATAL, msg); }

// ── Private helpers ───────────────────────────────────────────────────────

std::string Logger::levelStr(LogLevel level) const noexcept {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO:  return "INFO ";
        case LogLevel::WARN:  return "WARN ";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::FATAL: return "FATAL";
    }
    return "?????";
}

std::string Logger::timestamp() const {
    using namespace std::chrono;
    const auto now  = system_clock::now();
    const auto tt   = system_clock::to_time_t(now);
    const auto ms   = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

    // std::localtime is not re-entrant on all platforms; we call it only
    // while holding m_mutex, so concurrent access is serialised.
    std::tm tm_buf{};
#if defined(_WIN32)
    localtime_s(&tm_buf, &tt);
#else
    localtime_r(&tt, &tm_buf);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

} // namespace meridian
