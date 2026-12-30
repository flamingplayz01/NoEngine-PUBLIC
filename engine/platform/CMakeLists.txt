add_library(NoEnginePlatform STATIC
    src/Platform.cpp "include/NoEngine/platform/Window.h" "src/Window.cpp" "include/NoEngine/platform/Event.h" "include/NoEngine/platform/Key.h" "include/NoEngine/platform/Time.h" "src/Time.cpp" "include/NoEngine/Platform/Input.h" "src/Input.cpp")
add_library(NoEngine::Platform ALIAS NoEnginePlatform)

target_include_directories(NoEnginePlatform PUBLIC include)
target_link_libraries(NoEnginePlatform
    PUBLIC  NoEngine::Core
    PRIVATE SDL3::SDL3 OpenGL::GL glad)
target_compile_features(NoEnginePlatform PUBLIC cxx_std_20)
noengine_set_warnings(NoEnginePlatform)