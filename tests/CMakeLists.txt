add_executable(core_tests
    test_main.cpp
    core/test_version.cpp
    core/test_clock.cpp
    core/test_assert.cpp
    core/test_log.cpp
    core/test_handle_pool.cpp
    core/test_linear_arena.cpp
    core/test_pool_allocator.cpp
 "core/test_log_threads.cpp" "core/test_thread_util.cpp" "core/test_work_queue.cpp")
target_include_directories(core_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(core_tests PRIVATE NoEngine::Core doctest::doctest)
noengine_set_warnings(core_tests)

add_test(NAME core_tests COMMAND core_tests)