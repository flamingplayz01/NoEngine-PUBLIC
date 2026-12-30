#include <doctest/doctest.h>

#include <string>
#include <vector>

#include "NoEngine/Core/Container/Handle.h"
#include "NoEngine/Core/Container/HandlePool.h"
#include "support/AssertGuard.h"

using namespace NoEngine;

TEST_CASE("a default handle is null") {
    Handle<int> handle;
    CHECK(handle.isNull());
}

TEST_CASE("handles compare by index and generation") {
    Handle<int> a{1, 1};
    Handle<int> b{1, 1};
    Handle<int> c{1, 2};
    CHECK(a == b);
    CHECK(a != c);
}

TEST_CASE("a created handle is valid and returns the stored object") {
    HandlePool<std::string> pool;
    auto handle = pool.create(std::string("hello"));

    CHECK_FALSE(handle.isNull());
    CHECK(pool.isValid(handle));
    REQUIRE(pool.get(handle) != nullptr);
    CHECK(*pool.get(handle) == "hello");
    CHECK(pool.size() == 1);
}

TEST_CASE("a null handle is never valid") {
    HandlePool<int> pool;
    pool.create(1);
    Handle<int> null;
    CHECK_FALSE(pool.isValid(null));
    CHECK(pool.get(null) == nullptr);
}

TEST_CASE("destroy invalidates the handle and frees the slot") {
    HandlePool<int> pool;
    auto handle = pool.create(7);
    pool.destroy(handle);

    CHECK_FALSE(pool.isValid(handle));
    CHECK(pool.get(handle) == nullptr);
    CHECK(pool.size() == 0);
}

TEST_CASE("a stale handle stays invalid after its slot is reused") {
    // The whole point of the generation counter.
    HandlePool<int> pool;
    auto first = pool.create(1);
    pool.destroy(first);
    auto second = pool.create(2);

    CHECK(first.index == second.index);
    CHECK(first.generation != second.generation);
    CHECK_FALSE(pool.isValid(first));
    CHECK(pool.get(first) == nullptr);
    REQUIRE(pool.isValid(second));
    CHECK(*pool.get(second) == 2);
}

TEST_CASE("destroying one object does not affect the others") {
    HandlePool<int> pool;
    auto a = pool.create(10);
    auto b = pool.create(20);
    auto c = pool.create(30);
    pool.destroy(b);

    CHECK(pool.isValid(a));
    CHECK_FALSE(pool.isValid(b));
    CHECK(pool.isValid(c));
    CHECK(*pool.get(a) == 10);
    CHECK(*pool.get(c) == 30);
    CHECK(pool.size() == 2);
}

TEST_CASE("slots are reused rather than growing forever") {
    HandlePool<int> pool;
    auto first = pool.create(1);
    const auto index = first.index;
    for (int i = 0; i < 100; ++i) {
        auto h = pool.create(i);
        pool.destroy(h);
    }
    pool.destroy(first);
    auto again = pool.create(5);
    CHECK(again.index <= index + 1);
    CHECK(pool.size() == 1);
}

TEST_CASE("many create/destroy cycles keep every live handle correct") {
    HandlePool<int> pool;
    std::vector<Handle<int>> live;
    for (int round = 0; round < 50; ++round) {
        for (int i = 0; i < 20; ++i) {
            live.push_back(pool.create(round * 100 + i));
        }
        for (int i = 0; i < 10; ++i) {
            pool.destroy(live.back());
            live.pop_back();
        }
    }
    CHECK(pool.size() == live.size());
    for (auto handle : live) {
        CHECK(pool.isValid(handle));
    }
}

#if NE_ASSERTS_ENABLED
TEST_CASE("destroying a handle twice is caught by an assert") {
    TestSupport::ScopedThrowingAsserts guard;
    HandlePool<int> pool;
    auto handle = pool.create(1);
    pool.destroy(handle);
    CHECK_THROWS_AS(pool.destroy(handle), TestSupport::AssertFailure);
}
#else
TEST_CASE("destroying a stale handle twice does not corrupt the pool (release)") {
    HandlePool<int> pool;
    auto handle = pool.create(1);
    pool.destroy(handle);
    pool.destroy(handle);
    // Two creates must not hand out the same slot.
    auto a = pool.create(1);
    auto b = pool.create(2);
    CHECK(a.index != b.index);
}
#endif
