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
        //thread info later
        std::string message;
        // sequence?
    };
}