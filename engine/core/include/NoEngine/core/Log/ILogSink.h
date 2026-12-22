#pragma once
#include <iostream>
#include "NoEngine/Core/Log/LogType.h"

namespace NoEngine {

	class ILogSink {
	public:
		virtual ~ILogSink() = default;
		virtual void Write(const LogMessage& message) = 0;
	};
}