#pragma once
#include <cstdint>

namespace NoEngine {
	template<typename T>
	struct Handle {
		std::uint32_t index = UINT32_MAX;
		std::uint32_t generation = 0;

		bool isNull() {
			return index
		}
		bool operator==(const Handle& other) const {
			return index == other.index && generation == other.generation;
		}
		bool operator!=(const Handle& other) const {
			return !(*this == other);
		}
	};
}