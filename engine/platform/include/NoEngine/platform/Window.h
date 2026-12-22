#pragma once
#include <span>
#include <string>
#include <memory>

struct SDL_Window;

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
        ~Window() {};
        //std::span<const Event> PollEvents();   // pumps the OS, updates Input
        void SwapBuffers();
        bool ShouldClose() const;
        void RequestClose();
        int GetWidth() const;
        int GetHeight() const;
        void SetTitle(std::string_view title);
        //const Input& GetInput() const;
    private:
        SDL_Window* m_Window = nullptr;

        std::string title;
        int m_Width, m_Height;
    };
}