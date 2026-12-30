#pragma once
#include <span>
#include <string>
#include <memory>
#include <vector>
#include "NoEngine/Platform/Event.h"
#include "NoEngine/platform/Input.h"

struct SDL_Window;
struct SDL_GLContextState;

namespace NoEngine {

    // Window Info
    struct WindowDesc {
        std::string title = "NoEngine"; 
        int width = 1280, height = 720;
        bool vsync = true; 
        bool resizable = true;
    };

    // Actual window class object
    class Window {
    public:
        static std::unique_ptr<Window> Create(const WindowDesc& desc);
        ~Window();
        std::span<const Event> PollEvents();  
        void SwapBuffers();
        bool ShouldClose() const {
            return m_shouldClose;
        };
        void RequestClose() {
            m_shouldClose = true;
        };
        int GetWidth() const;
        int GetHeight() const;
        void SetTitle(std::string_view title);
        const Input& GetInput() const { return m_Input; }
    private:
        SDL_Window* m_Window = nullptr;
        SDL_GLContextState* m_GlContext = nullptr;

        std::string m_Title;
        int m_Width = 0, m_Height = 0;
        bool m_shouldClose = false;

        Input m_Input;
        std::vector<Event> m_events; // this frame's events (what the span points at)
    };
}