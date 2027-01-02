#include <doctest/doctest.h>

#include <atomic>
#include <chrono>
#include <future>
#include <memory>
#include <set>
#include <thread>
#include <vector>

#include "NoEngine/Core/Threading/WorkQueue.h"

using namespace NoEngine;
using namespace std::chrono_literals;

namespace {
    // Long enough that a slow CI machine passes, short enough that a deadlock fails the test instead of hanging it.
    constexpr auto kTimeout = 5s;

    // Note: doctest assertions are only made on the main thread. Worker threads just record results.
}

TEST_CASE("a new queue is empty and open") {
    WorkQueue<int> queue;
    CHECK(queue.Size() == 0);
    CHECK_FALSE(queue.IsClosed());
}

TEST_CASE("items come out in the order they went in") {
    WorkQueue<int> queue;
    for (int i = 0; i < 5; ++i) {
        CHECK(queue.Push(i));
    }
    CHECK(queue.Size() == 5);

    for (int i = 0; i < 5; ++i) {
        int value = -1;
        REQUIRE(queue.TryPop(value));
        CHECK(value == i);
    }
    CHECK(queue.Size() == 0);
}

TEST_CASE("TryPop on an empty queue returns false without blocking") {
    WorkQueue<int> queue;
    int value = 123;
    CHECK_FALSE(queue.TryPop(value));
    CHECK(value == 123); // untouched
}

TEST_CASE("WaitPop returns immediately when an item is already there") {
    // Catches the "missed wakeup" bug: the push happened before anyone started waiting.
    WorkQueue<int> queue;
    queue.Push(42);

    int value = 0;
    auto result = std::async(std::launch::async, [&] { return queue.WaitPop(value); });
    REQUIRE(result.wait_for(kTimeout) == std::future_status::ready);
    CHECK(result.get());
    CHECK(value == 42);
}

TEST_CASE("a sleeping WaitPop wakes up when an item is pushed") {
    WorkQueue<int> queue;
    int value = 0;
    auto result = std::async(std::launch::async, [&] { return queue.WaitPop(value); });

    std::this_thread::sleep_for(50ms); // let the consumer go to sleep first
    CHECK(result.wait_for(0ms) == std::future_status::timeout); // still waiting

    queue.Push(7);
    REQUIRE(result.wait_for(kTimeout) == std::future_status::ready);
    CHECK(result.get());
    CHECK(value == 7);
}

TEST_CASE("Close wakes every sleeping consumer and they return false") {
    WorkQueue<int> queue;
    constexpr int kConsumers = 6;

    std::vector<std::future<bool>> results;
    for (int i = 0; i < kConsumers; ++i) {
        results.push_back(std::async(std::launch::async, [&] {
            int value = 0;
            return queue.WaitPop(value);
            }));
    }

    std::this_thread::sleep_for(50ms);
    queue.Close();

    for (auto& result : results) {
        REQUIRE(result.wait_for(kTimeout) == std::future_status::ready);
        CHECK_FALSE(result.get());
    }
    CHECK(queue.IsClosed());
}

TEST_CASE("items already queued can still be taken after Close") {
    WorkQueue<int> queue;
    queue.Push(1);
    queue.Push(2);
    queue.Close();

    int value = 0;
    CHECK(queue.WaitPop(value));
    CHECK(value == 1);
    CHECK(queue.TryPop(value));
    CHECK(value == 2);

    // Now drained and closed: WaitPop returns false instead of sleeping forever.
    auto result = std::async(std::launch::async, [&] {
        int v = 0;
        return queue.WaitPop(v);
        });
    REQUIRE(result.wait_for(kTimeout) == std::future_status::ready);
    CHECK_FALSE(result.get());
}

TEST_CASE("Push after Close is rejected") {
    WorkQueue<int> queue;
    queue.Close();
    CHECK_FALSE(queue.Push(1));
    CHECK(queue.Size() == 0);
}

TEST_CASE("move-only items pass through the queue") {
    WorkQueue<std::unique_ptr<int>> queue;
    CHECK(queue.Push(std::make_unique<int>(99)));

    std::unique_ptr<int> out;
    REQUIRE(queue.TryPop(out));
    REQUIRE(out != nullptr);
    CHECK(*out == 99);
}

TEST_CASE("many producers and consumers: every item is taken exactly once") {
    constexpr int kProducers = 4;
    constexpr int kConsumers = 4;
    constexpr int kPerProducer = 5000;
    constexpr int kTotal = kProducers * kPerProducer;

    WorkQueue<int> queue;
    std::vector<std::vector<int>> taken(kConsumers); // each consumer writes only its own vector

    std::vector<std::thread> consumers;
    for (int c = 0; c < kConsumers; ++c) {
        consumers.emplace_back([&queue, &taken, c] {
            int value = 0;
            while (queue.WaitPop(value)) {
                taken[c].push_back(value);
            }
            });
    }

    std::vector<std::thread> producers;
    for (int p = 0; p < kProducers; ++p) {
        producers.emplace_back([&queue, p] {
            for (int i = 0; i < kPerProducer; ++i) {
                queue.Push(p * kPerProducer + i); // unique value per item
            }
            });
    }
    for (auto& producer : producers) {
        producer.join();
    }

    queue.Close(); // consumers drain the rest, then exit

    auto allJoined = std::async(std::launch::async, [&] {
        for (auto& consumer : consumers) {
            consumer.join();
        }
        });
    REQUIRE(allJoined.wait_for(kTimeout * 2) == std::future_status::ready);

    std::set<int> unique;
    std::size_t count = 0;
    for (const auto& list : taken) {
        count += list.size();
        unique.insert(list.begin(), list.end());
    }
    CHECK(count == static_cast<std::size_t>(kTotal));         // none lost
    CHECK(unique.size() == static_cast<std::size_t>(kTotal)); // none duplicated
    CHECK(queue.Size() == 0);
}

TEST_CASE("a single consumer sees items in the order they were pushed") {
    WorkQueue<int> queue;
    std::vector<int> taken;

    std::thread consumer([&] {
        int value = 0;
        while (queue.WaitPop(value)) {
            taken.push_back(value);
        }
        });

    for (int i = 0; i < 2000; ++i) {
        queue.Push(i);
    }
    queue.Close();
    consumer.join();

    REQUIRE(taken.size() == 2000);
    for (int i = 0; i < 2000; ++i) {
        CHECK(taken[i] == i);
    }
}

TEST_CASE("Size and IsClosed can be read while other threads push") {
    WorkQueue<int> queue;
    std::atomic<bool> stop{ false };
    std::atomic<int> pushed{ 0 };

    std::thread pusher([&] {
        int i = 0;
        while (!stop) {
            queue.Push(i++);
            pushed.fetch_add(1);
        }
    });

    // Make sure the pusher is actually running before we start reading.
    while (pushed.load() == 0) {
        std::this_thread::yield();
    }

    for (int i = 0; i < 5000; ++i) {
        (void)queue.Size();
        (void)queue.IsClosed();
    }
    stop = true;
    pusher.join();

    CHECK(queue.Size() == static_cast<std::size_t>(pushed.load()));
}