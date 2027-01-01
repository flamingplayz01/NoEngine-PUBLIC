#include <doctest/doctest.h>

#include <atomic>
#include <cstdio>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include "NoEngine/Core/Log/Log.h"
#include "NoEngine/Core/Log/Sinks/MemorySink.h"

using namespace NoEngine;

namespace {
    constexpr int kThreads = 8;
    constexpr int kMessagesPerThread = 1000;

    // Log has no RemoveSink, so register one big sink once and clear it at the start of each test.
    MemorySink& ThreadCapture() {
        static std::shared_ptr<MemorySink> sink = [] {
            auto s = std::make_shared<MemorySink>(kThreads * kMessagesPerThread * 2);
            Log::AddSink(s);
            return s;
            }();
        return *sink;
    }

    struct Fixture {
        Fixture() {
            ThreadCapture().ClearLogs();
            Log::SetLevel(LogLevel::Trace);
        }
        ~Fixture() { Log::SetLevel(LogLevel::Info); }
    };

    LogMessage MakeMessage(int number) {
        LogMessage m;
        m.level = LogLevel::Info;
        m.message = std::to_string(number);
        return m;
    }
}

TEST_CASE("many threads can log at once without losing or corrupting messages") {
    Fixture f;

    std::vector<std::thread> threads;
    for (int t = 0; t < kThreads; ++t) {
        threads.emplace_back([t] {
            for (int i = 0; i < kMessagesPerThread; ++i) {
                Log::Info("thread {} msg {}", t, i);
            }
            });
    }
    for (auto& thread : threads) {
        thread.join();
    }

    const auto messages = ThreadCapture().GetMessages();
    REQUIRE(messages.size() == static_cast<std::size_t>(kThreads * kMessagesPerThread));

    // Every expected message is present exactly once, with intact text.
    std::set<std::string> seen;
    for (const auto& m : messages) {
        CHECK(seen.insert(m.message).second);
    }
    for (int t = 0; t < kThreads; ++t) {
        for (int i = 0; i < kMessagesPerThread; ++i) {
            CHECK(seen.count("thread " + std::to_string(t) + " msg " + std::to_string(i)) == 1);
        }
    }
}

TEST_CASE("messages from one thread stay in order") {
    Fixture f;

    std::vector<std::thread> threads;
    for (int t = 0; t < kThreads; ++t) {
        threads.emplace_back([t] {
            for (int i = 0; i < kMessagesPerThread; ++i) {
                Log::Info("{} {}", t, i);
            }
            });
    }
    for (auto& thread : threads) {
        thread.join();
    }

    std::map<int, int> nextExpected;
    for (const auto& m : ThreadCapture().GetMessages()) {
        int t = 0;
        int i = 0;
        REQUIRE(std::sscanf(m.message.c_str(), "%d %d", &t, &i) == 2);
        CHECK(i == nextExpected[t]);
        nextExpected[t] = i + 1;
    }
}

TEST_CASE("each message records the thread that logged it") {
    Fixture f;

    std::vector<std::thread> threads;
    for (int t = 0; t < kThreads; ++t) {
        threads.emplace_back([] { Log::Info("hello"); });
    }
    for (auto& thread : threads) {
        thread.join();
    }

    std::set<std::size_t> ids;
    for (const auto& m : ThreadCapture().GetMessages()) {
        ids.insert(m.threadId);
    }
    CHECK(ids.size() == static_cast<std::size_t>(kThreads));

    ThreadCapture().ClearLogs();
    Log::Info("main thread");
    const auto main = ThreadCapture().GetMessages();
    REQUIRE(main.size() == 1);
    CHECK(ids.count(main[0].threadId) == 0);
}

TEST_CASE("changing the level while other threads log does not crash") {
    Fixture f;

    std::atomic<bool> stop{ false };
    std::vector<std::thread> loggers;
    for (int t = 0; t < 4; ++t) {
        loggers.emplace_back([&stop] {
            while (!stop) {
                Log::Trace("t");
                Log::Info("i");
                Log::Warn("w");
                Log::Error("e");
            }
            });
    }

    for (int i = 0; i < 2000; ++i) {
        Log::SetLevel(i % 2 == 0 ? LogLevel::Trace : LogLevel::Error);
    }
    stop = true;
    for (auto& thread : loggers) {
        thread.join();
    }
    CHECK(true); // passing means no crash or hang
}

TEST_CASE("a MemorySink ring buffer drops the oldest messages when full") {
    MemorySink sink(10);
    for (int i = 0; i < 25; ++i) {
        sink.Write(MakeMessage(i));
    }

    const auto messages = sink.GetMessages();
    REQUIRE(messages.size() == 10);
    CHECK(messages.front().message == "15");
    CHECK(messages.back().message == "24");
    for (std::size_t i = 1; i < messages.size(); ++i) {
        CHECK(std::stoi(messages[i].message) == std::stoi(messages[i - 1].message) + 1);
    }
}

TEST_CASE("a MemorySink that is not full returns messages oldest first") {
    MemorySink sink(10);
    for (int i = 0; i < 4; ++i) {
        sink.Write(MakeMessage(i));
    }
    const auto messages = sink.GetMessages();
    REQUIRE(messages.size() == 4);
    CHECK(messages.front().message == "0");
    CHECK(messages.back().message == "3");
}

TEST_CASE("a MemorySink can be read and written from different threads") {
    MemorySink sink(100);
    std::atomic<bool> stop{ false };

    std::thread writer([&] {
        int i = 0;
        while (!stop) {
            sink.Write(MakeMessage(i++));
        }
        });

    for (int i = 0; i < 2000; ++i) {
        const auto snapshot = sink.GetMessages();
        CHECK(snapshot.size() <= 100);
        for (std::size_t j = 1; j < snapshot.size(); ++j) {
            CHECK(std::stoi(snapshot[j].message) == std::stoi(snapshot[j - 1].message) + 1);
        }
    }
    stop = true;
    writer.join();
}

TEST_CASE("ClearLogs empties a MemorySink and it keeps working") {
    MemorySink sink(5);
    for (int i = 0; i < 8; ++i) {
        sink.Write(MakeMessage(i));
    }
    sink.ClearLogs();
    CHECK(sink.GetMessages().empty());

    sink.Write(MakeMessage(100));
    const auto messages = sink.GetMessages();
    REQUIRE(messages.size() == 1);
    CHECK(messages[0].message == "100");
}