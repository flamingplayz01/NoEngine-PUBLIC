#include <doctest/doctest.h>

#include <cstdint>
#include <vector>

#include "NoEngine/Core/Memory/PoolAllocator.h"
#include "support/AssertGuard.h"

using namespace NoEngine;

namespace {
    struct Counted {
        static inline int alive = 0;
        int value;
        explicit Counted(int v = 0) : value(v) { ++alive; }
        ~Counted() { --alive; }
        Counted(const Counted&) = delete;
        Counted& operator=(const Counted&) = delete;
    };

    struct alignas(32) Wide {
        float data[8]{};
    };
}

TEST_CASE("a new pool is empty") {
    PoolAllocator<int> pool(4);
    CHECK(pool.Capacity() == 4);
    CHECK(pool.InUse() == 0);
}

TEST_CASE("Create constructs the object with the given arguments") {
    PoolAllocator<Counted> pool(4);
    Counted* c = pool.Create(42);
    REQUIRE(c != nullptr);
    CHECK(c->value == 42);
    CHECK(Counted::alive == 1);
    CHECK(pool.InUse() == 1);
    pool.Destroy(c);
    CHECK(Counted::alive == 0);
    CHECK(pool.InUse() == 0);
}

TEST_CASE("Create returns nullptr when the pool is full") {
    PoolAllocator<int> pool(2);
    int* a = pool.Create(1);
    int* b = pool.Create(2);
    REQUIRE(a != nullptr);
    REQUIRE(b != nullptr);
    CHECK(pool.Create(3) == nullptr);
    CHECK(pool.InUse() == 2);
    pool.Destroy(a);
    pool.Destroy(b);
}

TEST_CASE("a destroyed slot is reused") {
    PoolAllocator<int> pool(1);
    int* a = pool.Create(1);
    REQUIRE(a != nullptr);
    pool.Destroy(a);
    int* b = pool.Create(2);
    REQUIRE(b != nullptr);
    CHECK(b == a);
    CHECK(*b == 2);
    pool.Destroy(b);
}

TEST_CASE("live objects never share an address") {
    PoolAllocator<int> pool(16);
    std::vector<int*> objects;
    for (int i = 0; i < 16; ++i) {
        int* p = pool.Create(i);
        REQUIRE(p != nullptr);
        objects.push_back(p);
    }
    for (std::size_t i = 0; i < objects.size(); ++i) {
        CHECK(*objects[i] == static_cast<int>(i));
        for (std::size_t j = i + 1; j < objects.size(); ++j) {
            CHECK(objects[i] != objects[j]);
        }
    }
    for (int* p : objects) {
        pool.Destroy(p);
    }
}

TEST_CASE("objects stay at the same address while the pool is used") {
    PoolAllocator<int> pool(8);
    int* first = pool.Create(1);
    const int* address = first;
    for (int i = 0; i < 5; ++i) {
        int* p = pool.Create(i);
        pool.Destroy(p);
    }
    CHECK(first == address);
    CHECK(*first == 1);
    pool.Destroy(first);
}

TEST_CASE("over-aligned types are placed correctly") {
    PoolAllocator<Wide> pool(4);
    std::vector<Wide*> objects;
    for (int i = 0; i < 4; ++i) {
        Wide* w = pool.Create();
        REQUIRE(w != nullptr);
        CHECK(reinterpret_cast<std::uintptr_t>(w) % 32 == 0);
        objects.push_back(w);
    }
    for (Wide* w : objects) {
        pool.Destroy(w);
    }
}

TEST_CASE("every destroyed object has its destructor run") {
    {
        PoolAllocator<Counted> pool(8);
        std::vector<Counted*> objects;
        for (int i = 0; i < 8; ++i) {
            objects.push_back(pool.Create(i));
        }
        CHECK(Counted::alive == 8);
        for (Counted* c : objects) {
            pool.Destroy(c);
        }
    }
    CHECK(Counted::alive == 0);
}

#if NE_ASSERTS_ENABLED
TEST_CASE("destroying a pointer the pool does not own is caught by an assert") {
    TestSupport::ScopedThrowingAsserts guard;
    PoolAllocator<int> pool(2);
    int outsider = 5;
    CHECK_THROWS_AS(pool.Destroy(&outsider), TestSupport::AssertFailure);
}
#endif
