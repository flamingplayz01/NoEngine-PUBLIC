add_executable(core_tests
    test_main.cpp
    core/test_version.cpp)
target_link_libraries(core_tests PRIVATE NoEngine::Core doctest::doctest)
noengine_set_warnings(core_tests)

add_test(NAME core_tests COMMAND core_tests)