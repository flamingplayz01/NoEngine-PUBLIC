#include <doctest/doctest.h>
#include <algorithm>
#include <string_view>
#include <NoEngine/core/Version.h>

TEST_CASE("Version is a major.minor.patch string") {
    const char* v = NoEngine::Version();
    REQUIRE(v != nullptr);

    std::string_view s(v);
    CHECK_FALSE(s.empty());
    CHECK(std::count(s.begin(), s.end(), '.') == 2);
}