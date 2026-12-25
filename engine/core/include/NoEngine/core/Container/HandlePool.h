#pragma once
#include <vector>
#include <optional>
#include <cstdint>
#include <utility>

#include "NoEngine/Core/Container/Handle.h"

namespace NoEngine {
	template<typename T>
	class HandlePool {
	public:
		template<typename T>
		Handle<T> create(T object)
		{
			uint32_t index;
			// Reuse an available slot or create a new one
			if (!m_FreeList.empty())
			{
				index = m_FreeList.back();
				m_FreeList.pop_back();
			}
			else
			{
				index = static_cast<uint32_t>(m_Slots.size());
				m_Slots.emplace_back();
			}
			Slot& slot = m_Slots[index];
			// Construct object in the slot
			slot.object.emplace(std::move(object));

			return Handle<T>{ index, slot.generation };
		}

		template<typename T>
		bool isValid(Handle<T> handle) const
		{
			if (handle.index >= m_Slots.size()) {
				return false;
			}
			const Slot& slot = m_Slots[handle.index];
			return slot.object.has_value() && slot.generation == handle.generation;
		}

		template<typename T>
		T* get(Handle<T> handle) {
			if (!isValid(handle)) {
				return nullptr;
			}
			return &m_Slots[handle.index].object.value();
		};

		template<typename T>
		void destroy(Handle<T> handle) {
			//assert(isValid(handle) && "Invalid or already destroyed handle!");
			Slot& slot = m_Slots[handle.index];
			// Destroy the object
			slot.object.reset();
			// Increment generation, skipping zero
			++slot.generation;
			if (slot.generation == 0) {
				++slot.generation;
			}
			// Make slot available for reuse
			m_FreeList.push_back(handle.index);
		};

		template<typename T>
		size_t size() const {
			return m_Slots.size() - m_FreeList.size();
		};
	private:
		struct Slot {
			std::optional<T> object;
			uint32_t generation = 1;
		};

		std::vector<Slot> m_Slots;
		std::vector<uint32_t> m_FreeList;
	};
}