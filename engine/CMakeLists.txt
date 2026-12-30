add_subdirectory(core)
add_subdirectory(platform)
add_subdirectory(app)

# Umbrella target: the game links just this.
add_library(NoEngine INTERFACE)
add_library(NoEngine::NoEngine ALIAS NoEngine)
target_link_libraries(NoEngine INTERFACE NoEngine::Core NoEngine::Platform NoEngine::App)