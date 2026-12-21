# NoEngine Architecture

## Goals
A modeular C++20 engine framework to handle large-worlds, thousands of simulated entities, asynchronus streaming and built-in profiling.

## Layers

```mermaid
flowchart TD
  Game["Game (separate repo)"]
  World["World: chunks, streaming, generation"]
  Sim["Sim: ECS, system scheduler"]
  Render["Render: device, 2D batch, 3D meshes"]
  Assets["Assets: async loading, handles"]
  Platform["Platform: window, input, files (SDL3)"]
  Core["Core: log, math, memory, jobs, profiler, clock"]
  Game --> World
  Game --> Sim
  Game --> Render
  World --> Sim
  World --> Assets
  Render --> Assets
  Render --> Platform
  Assets --> Platform
  Platform --> Core
  Sim --> Core
  Assets --> Core
  Render --> Core
```

Rules:
- Dependencies point downward only.
- Core is pure logic and standard C++. It never includes SDL or OpenGL.
- Platform is the only layer that includes SDL.
- The engine never knows about game concepts (conveyors, ships, and so on).
- Third-party types never appear in the public API.

## Frame flow

```mermaid
flowchart TD
  A["Platform: pump events, update input"] --> B["Clock: tick"]
  B --> C{"Accumulated time >= fixed step?"}
  C -- yes --> D["FixedUpdate: run sim systems via scheduler"]
  D --> E["Apply finished async results within budget"]
  E --> C
  C -- no --> F["Update: variable-rate game logic, camera"]
  F --> G["Render with interpolation alpha"]
  G --> H["Present, profiler: end frame"]
  H --> A
```

- Simulation runs at a fixed rate (for example 60 Hz) for determinism.
- Rendering runs as fast as allowed and interpolates between sim states.

## Threading model
- The main thread owns the OpenGL context and all ECS structural changes.
- Worker threads (job system) run pure work: chunk generation, meshing,
  file reads, parallel system iteration.
- Jobs never touch shared engine state directly. They produce results.
- The main thread applies finished results within a per-frame time budget.

## Ownership and handles
- Long-lived resources (textures, meshes, entities, chunks) are referenced by
  generational handles, not raw pointers.
- A stale handle is detected, not dereferenced.

## Application and game integration
- The engine owns the main loop (`Application`).
- The game supplies one or more `Module` objects with lifecycle hooks: startup, fixed update, update, shutdown.
- The game links one CMake target: `NoEngine::NoEngine`.