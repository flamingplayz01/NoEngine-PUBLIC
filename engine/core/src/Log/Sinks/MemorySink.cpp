#include "NoEngine/Core/Log/Sinks/MemorySink.h"

namespace NoEngine {
	void MemorySink::Write(const LogMessage& message)
	{
		m_Messages.push_back(message);
	}
	const std::vector<LogMessage>& MemorySink::GetMessages() const
	{
		return m_Messages;
	}
	void MemorySink::ClearLogs()
	{
		m_Messages.clear();
	}
}