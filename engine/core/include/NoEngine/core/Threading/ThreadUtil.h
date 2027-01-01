#pragma once
#include <cstdint>
#include <string>
#include <string_view>

namespace NoEngine {
	uint32_t CurrentThreadId();
	void SetThreadName(std::string_view name);
	std::string GetThreadName();
	unsigned HardwareThreadCount();
}