#include "NoEngine/Core/Log/Log.h"

namespace NoEngine {
    std::atomic<LogLevel> Log::s_Level = LogLevel::Info;
    std::mutex Log::s_Mutex;
    std::vector<std::shared_ptr<ILogSink>> Log::s_Sinks{};

    void Log::SetLevel(LogLevel level)
    {
        s_Level = level;
    }

    void Log::Dispatch(const LogMessage& message)
    {
        std::lock_guard<std::mutex> mtx(s_Mutex);
        for (auto& sink : s_Sinks) {
            sink->Write(message);
        }
    }
}