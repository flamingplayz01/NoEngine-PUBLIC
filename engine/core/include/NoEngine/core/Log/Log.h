#pragma once
#include <iostream>
#include <functional>
#include <format>
#include <chrono>

#include "LogType.h"
#include "ILogSink.h"

namespace NoEngine{
    class Log {
    public:
        static void SetLevel(LogLevel level); // Global Acceptance Level. Anything below gets rejected

        template<typename T, typename... Args>
        static void AddSink(Args&&... args) {
            s_Sinks.push_back(std::make_unique<T>(std::forward<Args>(args)...));
        };

        template<class... A> static void Trace(std::format_string<A...> fmt, A&&... args) {
            if (LogLevel::Trace < s_Level) {
                return;
            }

            LogMessage message;
            message.level = LogLevel::Trace;
            message.timestamp = std::chrono::system_clock::now();
            message.message = std::format(fmt, std::forward<A>(args)...);

            Dispatch(message);
        };
        template<class... A> static void Info(std::format_string<A...> fmt, A&&... args) {
            if (LogLevel::Info < s_Level) {
                return;
            }

            LogMessage message;
            message.level = LogLevel::Info;
            message.timestamp = std::chrono::system_clock::now();
            message.message = std::format(fmt, std::forward<A>(args)...);

            Dispatch(message);
        };
        template<class... A> static void Warn(std::format_string<A...> fmt, A&&... args) {
            if (LogLevel::Warn < s_Level) {
                return;
            }

            LogMessage message;
            message.level = LogLevel::Warn;
            message.timestamp = std::chrono::system_clock::now();
            message.message = std::format(fmt, std::forward<A>(args)...);

            Dispatch(message);
        };
        template<class... A> static void Error(std::format_string<A...> fmt, A&&... args) {
            if (LogLevel::Error < s_Level) {
                return;
            }

            LogMessage message;
            message.level = LogLevel::Error;
            message.timestamp = std::chrono::system_clock::now();
            message.message = std::format(fmt, std::forward<A>(args)...);

            Dispatch(message);
        };
    private:
        static LogLevel s_Level;
        static std::vector<std::unique_ptr<ILogSink>> s_Sinks;

        static void Dispatch(const LogMessage& message);
    };
}