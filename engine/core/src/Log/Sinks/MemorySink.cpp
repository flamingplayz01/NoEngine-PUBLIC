#include "NoEngine/Core/Log/Sinks/MemorySink.h"
#include <algorithm>

namespace NoEngine {
	void MemorySink::Write(const LogMessage& message)
	{
		std::lock_guard<std::mutex> mtx(m_Mutex);
		m_Messages[m_Head] = message;
		m_Head = (m_Head + 1) % m_Capacity;
		m_Count = std::min(m_Count + 1, m_Capacity);
	}
	std::vector<LogMessage> MemorySink::GetMessages() const
	{
		std::lock_guard<std::mutex> mtx(m_Mutex);

		std::vector<LogMessage> result;
		result.reserve(m_Count);

		const size_t start = (m_Head + m_Capacity - m_Count) % m_Capacity;

		for (size_t i = 0; i < m_Count; ++i)
		{
			result.push_back(m_Messages[(start + i) % m_Capacity]);
		}
		return result;
	}
	void MemorySink::ClearLogs()
	{
		std::lock_guard<std::mutex> mtx(m_Mutex);
		m_Head = 0;
		m_Count = 0;
	}
}