
#pragma once
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#include <NoEngine/Core/Log/ILogSink.h>
#include "NoEngine/Core/Log/LogType.h"
#include <NoEngine/Core/Log/Log.h>

namespace NoEngine {

    class ConsoleSink : public ILogSink {
    public:

        void Write(const LogMessage& message) override
        {
            auto time = std::chrono::system_clock::to_time_t(message.timestamp);

            std::tm localTime{};

#ifdef _WIN32
            localtime_s(&localTime, &time);
#else
            localtime_r(&time, &localTime);
#endif

            std::stringstream ss;
            ss << std::put_time(&localTime, "%H:%M:%S");

            std::cout << "[" << ss.str() << "] " << "[" << ToString(message.level) << "] " << message.message << '\n';
        }

    private:
        constexpr std::string_view ToString(LogLevel level)
        {
            switch (level)
            {
            case LogLevel::Trace: return "TRACE";
            case LogLevel::Info:  return "INFO";
            case LogLevel::Warn:  return "WARN";
            case LogLevel::Error: return "ERROR";
            }

            return "UNKNOWN";
        }
    };
}
