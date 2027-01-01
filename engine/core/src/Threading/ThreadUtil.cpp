#include "NoEngine/Core/Threading/ThreadUtil.h"

#include <atomic>
#include <string>
#include <thread>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace NoEngine {
    namespace {
        std::atomic<std::uint32_t> s_NextId{ 0 };          
        thread_local std::uint32_t s_Id = UINT32_MAX; 
        thread_local std::string s_Name;              

        // Windows thread names are UTF-16, so convert from UTF-8.
        std::wstring ToWide(std::string_view text) {
            if (text.empty()) {
                return {};
            }
            const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
            std::wstring result(static_cast<std::size_t>(length), L'\0');
            MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), length);
            return result;
        }
    }

    std::uint32_t CurrentThreadId() {
        if (s_Id == UINT32_MAX) {
            s_Id = s_NextId.fetch_add(1); 
        }
        return s_Id;
    }

    void SetThreadName(std::string_view name) {
        s_Name = name;
        SetThreadDescription(GetCurrentThread(), ToWide(name).c_str());
    }

    std::string GetThreadName() {
        if (s_Name.empty()) {
            return "Thread " + std::to_string(CurrentThreadId());
        }
        return s_Name;
    }

    unsigned HardwareThreadCount() {
        const unsigned threads = std::thread::hardware_concurrency();
        return threads == 0 ? 1 : threads;
    }

}