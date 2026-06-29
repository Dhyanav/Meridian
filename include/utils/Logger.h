#pragma once

#include <fstream>
#include <mutex>
#include <string>

namespace meridian {

enum class LogLevel : int {
    DEBUG = 0,
    INFO  = 1,
    WARN  = 2,
    ERROR = 3,
    FATAL = 4,
};

/// Thread-safe singleton logger.
///
/// Supports simultaneous console and file output with per-message timestamps.
/// All public methods are safe to call from multiple threads concurrently.
class Logger {
public:
    static Logger& instance();

    void setLevel(LogLevel level) noexcept;
    void setLogFile(const std::string& path);
    void enableConsole(bool enable) noexcept;

    void log(LogLevel level, const std::string& message);

    void debug(const std::string& msg);
    void info (const std::string& msg);
    void warn (const std::string& msg);
    void error(const std::string& msg);
    void fatal(const std::string& msg);

private:
    Logger()                         = default;
    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    [[nodiscard]] std::string levelStr(LogLevel level) const noexcept;
    [[nodiscard]] std::string timestamp() const;

    LogLevel      m_level{LogLevel::INFO};
    bool          m_consoleEnabled{true};
    std::ofstream m_logFile;
    std::mutex    m_mutex;
};

// ── Convenience macros ────────────────────────────────────────────────────
#define LOG_DEBUG(msg) ::meridian::Logger::instance().debug(msg)
#define LOG_INFO(msg)  ::meridian::Logger::instance().info(msg)
#define LOG_WARN(msg)  ::meridian::Logger::instance().warn(msg)
#define LOG_ERROR(msg) ::meridian::Logger::instance().error(msg)
#define LOG_FATAL(msg) ::meridian::Logger::instance().fatal(msg)

} // namespace meridian
