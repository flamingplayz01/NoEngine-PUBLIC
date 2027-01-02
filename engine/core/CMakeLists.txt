add_library(NoEngineCore STATIC
    src/Version.cpp "include/NoEngine/core/Log/Log.h" "include/NoEngine/core/Assert.h" "src/Assert.cpp" "include/NoEngine/core/Log/ILogSink.h" "src/Log/Log.cpp" "src/Log/Sinks/MemorySink.cpp" "include/NoEngine/core/Log/Sinks/ConsoleSink.h" "include/NoEngine/core/Log/LogType.h" "include/NoEngine/core/Clock.h"  "include/NoEngine/Core/Math.h" "include/NoEngine/Core/Container/Handle.h" "include/NoEngine/Core/Container/HandlePool.h"  "include/NoEngine/Core/Log/Sinks/FileSink.h" "include/NoEngine/Core/Memory/LinearArena.h" "include/NoEngine/Core/Memory/PoolAllocator.h" "include/NoEngine/Core/Threading/ThreadUtil.h" "src/Threading/ThreadUtil.cpp" "include/NoEngine/Core/Threading/WorkQueue.h")
add_library(NoEngine::Core ALIAS NoEngineCore)

target_include_directories(NoEngineCore PUBLIC include)
target_link_libraries(NoEngineCore PUBLIC glm::glm)
target_compile_features(NoEngineCore PUBLIC cxx_std_20)
noengine_set_warnings(NoEngineCore)