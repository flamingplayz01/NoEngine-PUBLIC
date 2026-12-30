#pragma once
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string_view>

#include "NoEngine/Core/Log/ILogSink.h"
#include "NoEngine/Core/Log/LogType.h"

namespace NoEngine {

    // Appends every log message to a text file.
    // Warnings and errors are flushed immediately so they survive a crash; lower levels are flushed by the OS.
    class FileSink : public ILogSink {
    public:
        explicit FileSink(const std::filesystem::path& path, bool append = true): m_File(path, append ? std::ios::out | std::ios::app : std::ios::out | std::ios::trunc) {}
        bool IsOpen() const { return m_File.is_open(); }
        void Write(const LogMessage& message) override {
            if (!m_File.is_open()) {
                return;
            }

            const std::time_t time = std::chrono::system_clock::to_time_t(message.timestamp);
            std::tm localTime{};
            localtime_s(&localTime, &time);

            m_File << '[' << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "] [" << LevelName(message.level) << "] " << message.message << '\n';

            if (message.level >= LogLevel::Warn) {
                m_File.flush();
            }
        }

    private:
        static constexpr std::string_view LevelName(LogLevel level) {
            switch (level) {
            case LogLevel::Trace: return "TRACE";
            case LogLevel::Info: return "INFO";
            case LogLevel::Warn: return "WARN";
            case LogLevel::Error: return "ERROR";
            }
            return "UNKNOWN";
        }

        std::ofstream m_File;
    };
}
