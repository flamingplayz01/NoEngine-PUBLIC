add_library(NoEngineCore STATIC
    src/Version.cpp)
add_library(NoEngine::Core ALIAS NoEngineCore)

target_include_directories(NoEngineCore PUBLIC include)
target_link_libraries(NoEngineCore PUBLIC glm::glm)
target_compile_features(NoEngineCore PUBLIC cxx_std_20)
noengine_set_warnings(NoEngineCore)