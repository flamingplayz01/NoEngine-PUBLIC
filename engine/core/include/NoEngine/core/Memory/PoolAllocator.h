#pragma once
#include <cstddef>
#include <new>
#include <utility>
#include <vector>

#include "NoEngine/Core/Assert.h"

namespace NoEngine {

    // Fixed number of equal size slots. Free slots form a linked list threaded through the slots themselves,
    // so Create and Destroy are O(1). Objects never move. Destroy every object before the pool goes away.
    template <typename T>
    class PoolAllocator {
    public:
        explicit PoolAllocator(std::size_t capacity) : m_Slots(capacity) {
            NE_ASSERT(capacity > 0, "pool needs at least one slot");
            for (std::size_t i = 0; i + 1 < capacity; ++i) {
                m_Slots[i].next = &m_Slots[i + 1];
            }
            m_Slots[capacity - 1].next = nullptr;
            m_FreeHead = &m_Slots[0];
        }

        PoolAllocator(const PoolAllocator&) = delete;
        PoolAllocator& operator=(const PoolAllocator&) = delete;

        // Returns nullptr when the pool is full.
        template <typename... Args>
        T* Create(Args&&... args) {
            if (!m_FreeHead) {
                return nullptr;
            }
            Slot* slot = m_FreeHead;
            m_FreeHead = slot->next;
            ++m_InUse;
            return new (slot->storage) T(std::forward<Args>(args)...);
        }

        void Destroy(T* object) {
            Slot* slot = reinterpret_cast<Slot*>(object);
            NE_ASSERT(slot >= m_Slots.data() && slot < m_Slots.data() + m_Slots.size(), "pointer does not belong to this pool");
            object->~T();
            slot->next = m_FreeHead;
            m_FreeHead = slot;
            --m_InUse;
        }

        std::size_t InUse() const { 
            return m_InUse; 
        }
        std::size_t Capacity() const { 
            return m_Slots.size(); 
        }

    private:
        union Slot {
            Slot* next;
            alignas(T) std::byte storage[sizeof(T)];
        };

        std::vector<Slot> m_Slots;
        Slot* m_FreeHead = nullptr;
        std::size_t m_InUse = 0;
    };

}