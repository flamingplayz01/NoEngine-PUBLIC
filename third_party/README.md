# third_party

Code in this folder is **generated or copied from elsewhere and committed on purpose**, so that a clean clone
builds with one command and no extra tools. Everything else (SDL3, glm, doctest) is fetched by CMake from
`cmake/Dependencies.cmake` with pinned tags.

## glad (OpenGL loader)

| | |
|---|---|
| Generator | [glad 2](https://github.com/Dav1dde/glad), version 2.0.8 (`pip install glad2`) |
| API | OpenGL 4.5, core profile |
| Extensions | none (GL 4.5 core already includes what the engine needs) |
| Licence | Generated files carry `(WTFPL OR CC0-1.0) AND Apache-2.0`. Keep the header comments. |

### Regenerate

From the repository root:

```
pip install glad2
python -m glad --api gl:core=4.5 --extensions= --out-path third_party/glad c
```

This rewrites:

```
third_party/glad/include/glad/gl.h
third_party/glad/include/KHR/khrplatform.h
third_party/glad/src/gl.c
```

Then rebuild. The loader is called once, right after the OpenGL context is created:
`gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)`.

Do not edit these files by hand. Change the command above and regenerate instead.
