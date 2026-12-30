#include <doctest/doctest.h>

#include <cstddef>
#include <cstdint>

#include "NoEngine/Core/Memory/LinearArena.h"

using namespace NoEngine;

namespace {
    bool IsAligned(const void* p, std::size_t alignment) {
        return reinterpret_cast<std::uintptr_t>(p) % alignment == 0;
    }

    struct Vec3 {
        float x, y, z;
        Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    };
}

TEST_CASE("a new arena is empty") {
    LinearArena arena(1024);
    CHECK(arena.Capacity() == 1024);
    CHECK(arena.Used() == 0);
}

TEST_CASE("allocations come back distinct and non-overlapping") {
    LinearArena arena(1024);
    auto* a = static_cast<std::byte*>(arena.Alloc(100, 1));
    auto* b = static_cast<std::byte*>(arena.Alloc(100, 1));
    REQUIRE(a != nullptr);
    REQUIRE(b != nullptr);
    CHECK(b >= a + 100);
    CHECK(arena.Used() >= 200);
}

TEST_CASE("allocations honour alignment") {
    LinearArena arena(1024);
    arena.Alloc(1, 1); // knock the cursor off alignment
    for (std::size_t alignment : {2u, 4u, 8u, 16u, 32u, 64u}) {
        void* p = arena.Alloc(3, alignment);
        REQUIRE(p != nullptr);
        CHECK(IsAligned(p, alignment));
    }
}

TEST_CASE("an allocation that does not fit returns nullptr and consumes nothing") {
    LinearArena arena(64);
    REQUIRE(arena.Alloc(60, 1) != nullptr);
    const auto usedBefore = arena.Used();
    CHECK(arena.Alloc(16, 1) == nullptr);
    CHECK(arena.Used() == usedBefore);
    CHECK(arena.Alloc(4, 1) != nullptr); // the remaining space is still usable
}

TEST_CASE("an allocation of exactly the remaining space succeeds") {
    LinearArena arena(64);
    CHECK(arena.Alloc(64, 1) != nullptr);
    CHECK(arena.Used() == 64);
    CHECK(arena.Alloc(1, 1) == nullptr);
}

TEST_CASE("Reset makes all the space available again") {
    LinearArena arena(128);
    arena.Alloc(128, 1);
    REQUIRE(arena.Alloc(1, 1) == nullptr);
    arena.Reset();
    CHECK(arena.Used() == 0);
    CHECK(arena.Alloc(128, 1) != nullptr);
}

TEST_CASE("Reset returns the same starting address") {
    LinearArena arena(128);
    void* first = arena.Alloc(8, 8);
    arena.Reset();
    void* again = arena.Alloc(8, 8);
    CHECK(first == again);
}

TEST_CASE("Create constructs an object in the arena") {
    LinearArena arena(256);
    Vec3* v = arena.Create<Vec3>(1.0f, 2.0f, 3.0f);
    REQUIRE(v != nullptr);
    CHECK(v->x == 1.0f);
    CHECK(v->y == 2.0f);
    CHECK(v->z == 3.0f);
    CHECK(IsAligned(v, alignof(Vec3)));
}

TEST_CASE("Create returns nullptr when the arena is full") {
    LinearArena arena(8);
    CHECK(arena.Create<Vec3>(0.f, 0.f, 0.f) == nullptr);
}
