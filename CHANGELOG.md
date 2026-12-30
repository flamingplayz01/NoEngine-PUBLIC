# Changelog

All notable changes to NoEngine are recorded here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses
[Semantic Versioning](https://semver.org/). Versions below 1.0.0 may change the API between releases.

## [Unreleased]

### Added
- **Core:** `Assert` (`NE_ASSERT`, `NE_VERIFY`, `NE_UNREACHABLE`, replaceable handler), `Log` with levels and
  pluggable sinks (`ConsoleSink`, `MemorySink`, `FileSink`), `Math` aliases over glm, fixed-timestep `Clock`,
  `Handle` and `HandlePool`, `PoolAllocator`, `LinearArena`.
- **Platform:** SDL3 `Window` with an OpenGL 4.5 core context (glad 2 loader), `Input` (keyboard, mouse, scroll),
  engine-owned `Event` and `Key` types, high-resolution `NowSeconds()`.
- **App:** `Application` (owns the window, clock and main loop) and the `Module` interface for game code.
- **Samples:** `01_window` (opens a window, Escape quits).
- **Tests:** doctest suite for core (clock, assert, log, handle pool, allocators).
- **Docs:** architecture overview and architecture decision records (`docs/decisions/`).
- **Tooling:** CMake presets, Windows CI (GitHub Actions), `.clang-format`, `.gitattributes`.

<!--
When v0.1.0 is released:
  1. Rename "[Unreleased]" to "[0.1.0] - YYYY-MM-DD".
  2. Add a fresh empty "[Unreleased]" section above it.
  3. Add comparison links at the bottom of this file.
-->
