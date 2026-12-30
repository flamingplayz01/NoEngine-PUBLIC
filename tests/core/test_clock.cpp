#include <doctest/doctest.h>
#include <NoEngine/core/Clock.h>

using NoEngine::Clock;

namespace {
    int CountSteps(Clock& c) {
        int n = 0;
        while (c.ConsumeFixedStep()) ++n;
        return n;
    }
}

TEST_CASE("the first Tick measures nothing") {
    Clock c(0.25, 10.0);
    c.Tick(100.0); // clock starts at an arbitrary time
    CHECK(c.GetDeltaTime() == doctest::Approx(0.0));
    CHECK(CountSteps(c) == 0);
}

TEST_CASE("time accumulates until a whole step is owed") {
    Clock c(0.25, 10.0);
    c.Tick(0.0);

    c.Tick(0.125); // bank 0.125, can't afford a step
    CHECK(CountSteps(c) == 0);

    c.Tick(0.375); // bank 0.375, one step, 0.125 left
    CHECK(CountSteps(c) == 1);

    c.Tick(1.0); // bank 0.75, three steps, nothing left
    CHECK(CountSteps(c) == 3);
}

TEST_CASE("Alpha is the leftover fraction of a step") {
    Clock c(0.25, 10.0);
    c.Tick(0.0);
    c.Tick(0.375);
    CountSteps(c); // leaves 0.125 in the bank
    CHECK(c.Alpha() == doctest::Approx(0.5));
}

TEST_CASE("huge frame times are clamped") {
    Clock c(0.25, 1.0);
    c.Tick(0.0);
    c.Tick(100.0); // 100 s freeze, but max is 1 s
    CHECK(CountSteps(c) == 4);
    CHECK(c.GetTotalTime() == doctest::Approx(1.0));
}

TEST_CASE("time going backwards never creates negative time") {
    Clock c(0.25, 10.0);
    c.Tick(5.0);
    c.Tick(4.0);
    CHECK(c.GetDeltaTime() == doctest::Approx(0.0));
    CHECK(CountSteps(c) == 0);
}

TEST_CASE("time scale pauses and slows the simulation") {
    Clock c(0.25, 10.0);
    c.Tick(0.0);

    c.SetTimeScale(0.0);
    c.Tick(5.0);
    CHECK(CountSteps(c) == 0); // paused

    c.SetTimeScale(0.5);
    c.Tick(6.0); // 1 real second = 0.5 game seconds
    CHECK(CountSteps(c) == 2);
}

TEST_CASE("frame count increases once per Tick after the first") {
    Clock c(0.25, 10.0);
    c.Tick(0.0);
    CHECK(c.GetFrameCount() == 0);
    c.Tick(1.0);
    c.Tick(2.0);
    CHECK(c.GetFrameCount() == 2);
}