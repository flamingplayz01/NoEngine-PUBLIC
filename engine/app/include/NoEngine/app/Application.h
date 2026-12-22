#pragma once
#include <memory>
#include <string>
#include <vector>

#include "NoEngine/Platform/Window.h"
#include "NoEngine/App/Module.h"

namespace NoEngine {
    struct ApplicationConfig {
        WindowDesc winDesc;
    };

    class Application {
    public:
        explicit Application(const ApplicationConfig& config = {});
        ~Application();

        void AddModule(std::unique_ptr<Module> module); // call before Run()
        int  Run(); // returns an exit code
        void RequestQuit() { m_quit = true; }


        Window& GetWindow();
    private:
        ApplicationConfig m_config;
        std::unique_ptr<Window> m_window;
        std::vector<std::unique_ptr<Module>> m_modules;
        bool m_running = false; // Just a bool to see if the main loop on
        bool m_quit = false;
    };
}