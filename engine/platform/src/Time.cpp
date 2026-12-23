#include "NoEngine/platform/Time.h"
#include <SDL3/SDL_timer.h>

namespace NoEngine {
    double NowSeconds() {
        static const Uint64 start = SDL_GetPerformanceCounter();
        static const double ticksPerSecond = static_cast<double>(SDL_GetPerformanceFrequency());

        return static_cast<double>(SDL_GetPerformanceCounter() - start) / ticksPerSecond;
    }
}