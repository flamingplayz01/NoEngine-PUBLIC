add_library(glad STATIC glad/src/gl.c)
target_include_directories(glad SYSTEM PUBLIC glad/include)