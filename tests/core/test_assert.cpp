#include <doctest/doctest.h>

#include <string>

#include <NoEngine/core/Assert.h>

using namespace NoEngine;

struct AssertFailure {
    std::string expression;
};

// Handler that throws instead of aborting, so a test can catch it.
void ThrowingHandler(const AssertInfo& info) {
    throw AssertFailure{
      info.expression
    };
}

// Puts the old handler back when the test ends, even if it fails.
struct ScopedHandler {
    AssertHandler previous;
    explicit ScopedHandler(AssertHandler h) : previous(SetAssertHandler(h)) {}
    ~ScopedHandler() {
        SetAssertHandler(previous);
    }
};

TEST_CASE("NE_VERIFY always evaluates its condition") {
    int calls = 0;
    NE_VERIFY(++calls == 1, "should pass");
    CHECK(calls == 1);
}

#if NE_ASSERTS_ENABLED
namespace {

    TEST_CASE("a passing assert does nothing") {
        ScopedHandler guard(ThrowingHandler);
        CHECK_NOTHROW([] {
            NE_ASSERT(1 + 1 == 2, "fine");
            }());
    }

    TEST_CASE("a failing assert goes to the handler") {
        ScopedHandler guard(ThrowingHandler);
        CHECK_THROWS_AS([] {
            NE_ASSERT(1 + 1 == 3, "math is broken");
            }(), AssertFailure);
    }

    TEST_CASE("the handler receives the condition as text") {
        ScopedHandler guard(ThrowingHandler);
        int x = 1;
        try {
            NE_ASSERT(x > 2);
            FAIL("assert did not fire");
        }
        catch (const AssertFailure& f) {
            CHECK(f.expression == "x > 2");
        }
    }

#else

TEST_CASE("asserts are compiled out when disabled") {
    int calls = 0;
    auto sideEffect = [&] {
        ++calls;
        return false;
        };
    NE_ASSERT(sideEffect(), "never evaluated");
    CHECK(calls == 0);
}

#endif

}