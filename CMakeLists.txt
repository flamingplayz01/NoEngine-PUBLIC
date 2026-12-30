cmake_minimum_required(VERSION 3.24)
project(NoEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Tests and samples default to ON only when this is the top-level project,
# so your private game repo can add_subdirectory() the engine without building them.
option(NOENGINE_BUILD_TESTS   "Build unit tests" ${PROJECT_IS_TOP_LEVEL})
option(NOENGINE_BUILD_SAMPLES "Build samples"    ${PROJECT_IS_TOP_LEVEL})
option(NOENGINE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

include(CompilerWarnings)
include(Dependencies)

add_subdirectory(third_party)
add_subdirectory(engine)

if(NOENGINE_BUILD_SAMPLES)
    add_subdirectory(samples)
endif()

if(NOENGINE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()