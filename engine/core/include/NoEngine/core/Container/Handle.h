#pragma once
#include <cstdint>

namespace NoEngine {
	template<typename T>
    struct Handle {
        std::uint32_t index = UINT32_MAX;
        std::uint32_t generation = 0; // 0 means "null" live slots start at generation 1

        bool isNull() const { 
            return generation == 0; 
        }
        bool operator==(const Handle& other) const { 
            return index == other.index && generation == other.generation; 
        }
        bool operator!=(const Handle& other) const { 
            return !(*this == other); 
        }
    };
}