#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

#include "NoEngine/Core/Assert.h"
#include "NoEngine/Core/Container/Handle.h"

namespace NoEngine {
    template <typename T>
    class HandlePool {
    public:
        Handle<T> create(T object) {
            std::uint32_t index;
            if (!m_FreeList.empty()) {
                index = m_FreeList.back();
                m_FreeList.pop_back();
            }
            else {
                index = static_cast<std::uint32_t>(m_Slots.size());
                m_Slots.emplace_back();
            }
            Slot& slot = m_Slots[index];
            slot.object.emplace(std::move(object));
            return Handle<T>{index, slot.generation};
        }

        bool isValid(Handle<T> handle) const {
            if (handle.index >= m_Slots.size()) {
                return false;
            }
            const Slot& slot = m_Slots[handle.index];
            return slot.object.has_value() && slot.generation == handle.generation;
        }

        T* get(Handle<T> handle) {
            return isValid(handle) ? &*m_Slots[handle.index].object : nullptr;
        }

        void destroy(Handle<T> handle) {
            NE_ASSERT(isValid(handle), "invalid or already destroyed handle");
            if (!isValid(handle)) {
                return;
            }
            Slot& slot = m_Slots[handle.index];
            slot.object.reset();
            if (++slot.generation == 0) { // skip 0, it means null
                ++slot.generation;
            }
            m_FreeList.push_back(handle.index);
        }

        std::size_t size() const { 
            return m_Slots.size() - m_FreeList.size(); 
        }

    private:
        struct Slot {
            std::optional<T> object;
            std::uint32_t generation = 1;
        };

        std::vector<Slot> m_Slots;
        std::vector<std::uint32_t> m_FreeList;
    };
}