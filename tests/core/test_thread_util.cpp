#include <doctest/doctest.h>

#include <set>
#include <string>
#include <thread>
#include <vector>

#include "NoEngine/Core/Threading/ThreadUtil.h"

using namespace NoEngine;

TEST_CASE("the thread ID is stable within one thread") {
    CHECK(CurrentThreadId() == CurrentThreadId());
}

TEST_CASE("different threads get different IDs") {
    const auto mainId = CurrentThreadId();
    std::uint32_t otherId = mainId;
    std::thread t([&] { otherId = CurrentThreadId(); });
    t.join();
    CHECK(otherId != mainId);
}

TEST_CASE("many threads asking at once never get a duplicate ID") {
    constexpr int kThreads = 32;
    std::vector<std::uint32_t> ids(kThreads);
    std::vector<std::thread> threads;
    for (int i = 0; i < kThreads; ++i) {
        threads.emplace_back([&ids, i] { ids[i] = CurrentThreadId(); });
    }
    for (auto& t : threads) {
        t.join();
    }
    std::set<std::uint32_t> unique(ids.begin(), ids.end());
    CHECK(unique.size() == ids.size());
}

TEST_CASE("a thread name can be set and read back") {
    std::string name;
    std::thread t([&] {
        SetThreadName("Worker 7");
        name = GetThreadName();
        });
    t.join();
    CHECK(name == "Worker 7");
}

TEST_CASE("an unnamed thread gets a default name containing its ID") {
    std::string name;
    std::uint32_t id = 0;
    std::thread t([&] {
        id = CurrentThreadId();
        name = GetThreadName();
        });
    t.join();
    CHECK(name == "Thread " + std::to_string(id));
}

TEST_CASE("each thread keeps its own name") {
    std::string a;
    std::string b;
    std::thread t1([&] { SetThreadName("A"); a = GetThreadName(); });
    std::thread t2([&] { SetThreadName("B"); b = GetThreadName(); });
    t1.join();
    t2.join();
    CHECK(a == "A");
    CHECK(b == "B");
}

TEST_CASE("the hardware thread count is at least 1") {
    CHECK(HardwareThreadCount() >= 1);
}