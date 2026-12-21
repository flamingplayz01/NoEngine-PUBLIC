#include <doctest/doctest.h>
#include <noengine/core/Version.h>
TEST_CASE("version is set") { CHECK(NoEngine::Version() != nullptr); }