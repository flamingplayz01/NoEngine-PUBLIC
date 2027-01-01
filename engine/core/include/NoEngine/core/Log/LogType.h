#pragma once
#include <chrono>
#include <string>

namespace NoEngine {
    // All Log levels
    enum class LogLevel { Trace, Info, Warn, Error };

    // Log message struct
    struct LogMessage {
        LogLevel level;
        std::chrono::system_clock::time_point timestamp;
        std::size_t threadId;
        std::string message;
        // sequence?
    };
}