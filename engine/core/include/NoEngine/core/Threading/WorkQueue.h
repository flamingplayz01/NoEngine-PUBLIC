#pragma once
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <utility>

namespace NoEngine {

    template <typename T>
    class WorkQueue {
    public:
        WorkQueue() = default;
        WorkQueue(const WorkQueue&) = delete;      
        WorkQueue& operator=(const WorkQueue&) = delete;

        // Push new job T into queue, making thread safe and notify a single worker an item been pushed back
        bool Push(T item) {
            std::unique_lock<std::mutex> mtx(m_Mutex);
            if (m_Closed) {
                return false;
            }

            m_Items.push_back(std::move(item));

            mtx.unlock();
            m_NotEmpty.notify_one();
            return true;
        }

        // Sleep and wait until a notification from Push to actually do work
        bool WaitPop(T& out) {
            std::unique_lock<std::mutex> mtx(m_Mutex);
            m_NotEmpty.wait(mtx, [this] { return !m_Items.empty() || m_Closed; }); // sleep till waken
            if (m_Items.empty()) {
                return false;
            }
            out = std::move(m_Items.front());
            m_Items.pop_front();
            return true;
        }

        // Never blocks. Returns false if nothing is available right now.
        bool TryPop(T& out) {
            std::unique_lock<std::mutex> mtx(m_Mutex);
            if (m_Items.empty()) {
                return false;
            }
            out = std::move(m_Items.front());
            m_Items.pop_front();
            return true;
        }


        void Close() {
            std::lock_guard<std::mutex> lock(m_Mutex);
            m_Closed = true;
            m_NotEmpty.notify_all();
        }
        bool IsClosed() const {
            return m_Closed;
        };
        std::size_t Size() const {
            return m_Items.size();
        };
    private:
        mutable std::mutex m_Mutex;      
        std::condition_variable m_NotEmpty; 
        std::deque<T> m_Items;               
        bool m_Closed = false;
    };

}