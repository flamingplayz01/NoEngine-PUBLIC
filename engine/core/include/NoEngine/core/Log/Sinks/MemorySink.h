#pragma once
#include <vector>
#include <mutex>

#include "NoEngine/Core/Log/LogType.h"
#include "NoEngine/Core/Log/ILogSink.h"
#include "NoEngine/Core/Assert.h"

namespace NoEngine {

	class MemorySink : public ILogSink {
	public:
		explicit MemorySink(std::size_t capacity = 10000) : m_Messages(capacity), m_Capacity(capacity) {
			NE_ASSERT(capacity > 0);
		};
		void Write(const LogMessage& message) override;
		std::vector<LogMessage> GetMessages() const;
		void ClearLogs();

		// Debug purpose mainly
		const std::size_t GetCapacity() const {
			std::lock_guard<std::mutex> mtx(m_Mutex);
			return m_Capacity;
		}
		const std::size_t GetCount() const {
			std::lock_guard<std::mutex> mtx(m_Mutex);
			return m_Count;
		}
		const std::size_t GetHead() const {
			std::lock_guard<std::mutex> mtx(m_Mutex);
			return m_Head;
		}
	private:
		std::vector<LogMessage> m_Messages; // Circular buffer
		std::size_t m_Head = 0;
		std::size_t m_Count = 0;
		std::size_t m_Capacity;

		mutable std::mutex m_Mutex;
	};
}