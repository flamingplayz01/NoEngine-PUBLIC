# NoEngine

A modular **C++20 game engine framework** built for large-world, automation-heavy sandbox games: chunked worlds,
thousands of simulated entities, asynchronous streaming and built-in profiling.

> **Status: pre-release (v0.1.0 in progress).** The engine is built one layer at a time and each version ships
> with a runnable sample. See the [roadmap](#roadmap) for what exists and what is planned.

<!-- TODO (v1.0.0): add a GIF of the samples and a benchmark table here. -->

## Design goals

- **Layered, one-way dependencies.** Core knows nothing about the OS; platform is the only code that touches SDL;
  the engine never knows about game concepts. See [`docs/architecture.md`](docs/architecture.md).
- **Data-oriented and parallel.** Fixed-timestep simulation, a job system and an ECS scheduler are planned so the
  simulation scales across cores.
- **Measurable.** A profiler with a Chrome/Perfetto trace export is planned before any heavy feature, so every later
  feature can be measured.
- **Honest scope.** Decisions and trade-offs are written down in [`docs/decisions/`](docs/decisions/).

## What works today (v0.1.0)

| Layer | Contents |
|---|---|
| Core | assert, logging with pluggable sinks, math aliases, fixed-timestep clock, generational handles and handle pool, pool allocator, linear arena |
| Platform | SDL3 window, OpenGL 4.5 core context, keyboard and mouse input, engine-owned events |
| App | `Application` main loop, `Module` interface for game code |

## Build

Requirements: **Windows**, Visual Studio 2022 (Desktop development with C++, which includes CMake), Git.
Dependencies (SDL3, glm, doctest) are downloaded by CMake on first configure. Nothing else to install.

**Visual Studio:** `File > Open > Folder`, pick the repository root, choose the `x64 Debug` preset, then build.

**Command line** (Developer PowerShell for VS 2022):

```
cmake --preset x64-debug
cmake --build out/build/x64-debug
ctest --test-dir out/build/x64-debug --output-on-failure
```

Run the sample from `out/build/x64-debug/samples/` (`sample_01_window.exe`).

Tested on: Windows 11, MSVC 2022. Linux CI arrives with the job system (v0.2.0).

## Using the engine from a game

The game links one CMake target and implements one or more `Module`s. The engine owns the loop.

```cmake
add_subdirectory(extern/NoEngine)
target_link_libraries(MyGame PRIVATE NoEngine::NoEngine)
```

```cpp
#include <NoEngine/App/Application.h>

class MyGame : public NoEngine::Module {
public:
    void OnStartup(NoEngine::Application& app) override { m_app = &app; }
    void OnUpdate(double) override {
        if (m_app->GetInput().WasKeyPressed(NoEngine::Key::Escape)) m_app->RequestQuit();
    }
private:
    NoEngine::Application* m_app = nullptr;
};

int main() {
    NoEngine::Application app;
    app.AddModule(std::make_unique<MyGame>());
    return app.Run();
}
```

## Repository layout

```
engine/
  core/       log, assert, math, clock, handles, allocators      (no SDL, no OpenGL)
  platform/   window, input, events, timer                        (the only layer that includes SDL)
  app/        Application and Module
samples/      one small program per milestone
tests/        doctest unit tests for headless code
docs/         architecture.md and decisions/ (ADRs)
third_party/  generated code committed on purpose (glad); see its README
cmake/        warning flags and dependency declarations
```

## Roadmap

| Version | Focus | State |
|---|---|---|
| v0.1.0 | Core basics, window, input, application loop | In progress |
| v0.2.0 | Job system, profiler, Chrome trace export, debug overlay | Planned |
| v0.3.0 | OpenGL render device, 2D sprite batch | Planned |
| v0.4.0 | ECS and parallel system scheduler | Planned |
| v0.5.0 | 3D renderer: meshes, lighting, instancing, culling | Planned |
| v0.6.0 | Asynchronous asset loading | Planned |
| v0.7.0 | Chunked world and streaming | Planned |
| v1.0.0 | Polish: benchmarks, docs, clean-clone verification | Planned |

Release notes are in [`CHANGELOG.md`](CHANGELOG.md).

## Licence

MIT. See [`LICENSE`](LICENSE). Third-party code keeps its own licence; see `third_party/README.md`.
