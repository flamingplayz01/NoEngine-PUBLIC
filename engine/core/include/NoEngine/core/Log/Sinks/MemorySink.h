#pragma once
#include <vector>
#include "NoEngine/Core/Log/LogType.h"
#include "NoEngine/Core/Log/ILogSink.h"

namespace NoEngine {

	class MemorySink : public ILogSink {
	public:
		void Write(const LogMessage& message) override;
		const std::vector<LogMessage>& GetMessages() const;
		void ClearLogs();
	private:
		std::vector<LogMessage> m_Messages;
	};
}