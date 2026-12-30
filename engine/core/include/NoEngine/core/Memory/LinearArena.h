#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <utility>

namespace NoEngine {

    // Bump allocator: hands out memory by moving a cursor forward. Free everything at once with Reset().
    // Does not run destructors, so only put trivially-destructible data in it.
    class LinearArena {
    public:
        explicit LinearArena(std::size_t capacityBytes): m_Capacity(capacityBytes), m_Buffer(new std::byte[capacityBytes]) {}

        LinearArena(const LinearArena&) = delete;
        LinearArena& operator=(const LinearArena&) = delete;

        // Returns nullptr (and consumes nothing) if it doesn't fit. alignment must be a power of two.
        void* Alloc(std::size_t size, std::size_t alignment) {
            const auto base = reinterpret_cast<std::uintptr_t>(m_Buffer.get());
            const std::uintptr_t aligned = (base + m_Offset + alignment - 1) & ~(std::uintptr_t(alignment) - 1);
            const std::size_t end = static_cast<std::size_t>(aligned - base) + size;
            if (end > m_Capacity) {
                return nullptr;
            }
            m_Offset = end;
            return reinterpret_cast<void*>(aligned);
        }

        template <typename T, typename... Args>
        T* Create(Args&&... args) {
            void* memory = Alloc(sizeof(T), alignof(T));
            return memory ? new (memory) T(std::forward<Args>(args)...) : nullptr;
        }

        void Reset() { m_Offset = 0; }
        std::size_t Used() const { return m_Offset; }
        std::size_t Capacity() const { return m_Capacity; }

    private:
        std::size_t m_Capacity;
        std::unique_ptr<std::byte[]> m_Buffer;
        std::size_t m_Offset = 0;
    };

}