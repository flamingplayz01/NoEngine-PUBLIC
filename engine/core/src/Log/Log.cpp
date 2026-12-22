#include "NoEngine/Core/Log/Log.h"

namespace NoEngine {
    LogLevel Log::s_Level = LogLevel::Trace;
    std::vector<std::unique_ptr<ILogSink>> Log::s_Sinks{};

    void Log::SetLevel(LogLevel level)
    {
        s_Level = level;
    }

    void Log::Dispatch(const LogMessage& message)
    {
        for (auto& sink : s_Sinks) {
            sink->Write(message);
        }
    }
}