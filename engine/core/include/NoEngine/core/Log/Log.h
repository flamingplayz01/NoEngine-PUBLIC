#pragma once
#include <iostream>
#include <functional>
#include <format>
#include <chrono>

#include <memory>
#include <vector>
#include <utility>

#include "LogType.h"
#include "ILogSink.h"

namespace NoEngine {
    class Log {
    public:
        static void SetLevel(LogLevel level); // Global Acceptance Level. Anything below gets rejected

        static void AddSink(std::shared_ptr<ILogSink> sink) {
            s_Sinks.push_back(std::move(sink));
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
        static std::vector<std::shared_ptr<ILogSink>> s_Sinks;

        static void Dispatch(const LogMessage& message);
    };
}