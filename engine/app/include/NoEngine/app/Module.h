#pragma once
#include "NoEngine/Platform/Event.h"

namespace NoEngine {
    class Application; // forward declaration avoids a circular include
    class Module {
    public:
        virtual ~Module() = default;

        virtual void OnStartup(Application&) {}
        virtual void OnEvent(const Event&) {}
        virtual void OnFixedUpdate(double /*dt*/) {}
        virtual void OnUpdate(double /*dt*/) {}
        virtual void OnShutdown() {}
    };

}