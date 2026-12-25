#include <NoEngine/App/Application.h>


#include <NoEngine/Core/Log/Log.h>
#include <NoEngine/core/Log/Sinks/MemorySink.h>
#include <NoEngine/core/Log/Sinks/ConsoleSink.h>

#include "NoEngine/platform/Time.h"
#include "NoEngine/core/Clock.h"

#include "NoEngine/Core/Assert.h"

namespace NoEngine {
    Application::Application(const ApplicationConfig& config) : m_config(config), m_Clock(1.0/60.0) {
        m_ConsoleSink = std::make_shared<ConsoleSink>();
        m_MemorySink = std::make_shared<MemorySink>();
 
        Log::AddSink(m_ConsoleSink);
        Log::AddSink(m_MemorySink);
    }
    Application::~Application() = default;


    void Application::AddModule(std::unique_ptr<Module> module)
    {
        NE_ASSERT(module, "AddModule: null module");
        NE_ASSERT(!m_running, "AddModule: cannot add modules while running");
        m_modules.push_back(std::move(module));
    }

    Window& Application::GetWindow()
    {
        NE_ASSERT(m_window, "GetWindow: window only exists during Run()");
        return *m_window;
    }

    int Application::Run()
    {
        // Configure window properties
        WindowDesc desc;
        desc.title = m_config.winDesc.title;
        desc.width = m_config.winDesc.width;
        desc.height = m_config.winDesc.height;

        // Create the application window
        m_window = Window::Create(m_config.winDesc);
        if (!m_window) {
            return 1;
        }

        // Initialise all registered modules
        m_running = true;
        for (auto& m : m_modules) {
            m->OnStartup(*this);
        }

        // Initialise the application clock and frame timing
        m_Clock.Tick(NowSeconds());

        // Main application loop
        while (!m_quit && !m_window->ShouldClose()) {
            Log::Trace("FRAME START");
            // Process queued window and input events
            // Handles events such as keyboard input, mouse input and window messages
            auto events = m_window->PollEvents();
            for (const Event& e : events) {
                if (const auto* size = std::get_if<WindowResizeEvent>(&e)) {
                    m_config.winDesc.width = size->width;
                    m_config.winDesc.height = size->height;
                    Log::Info("Resize to: {}, {}", size->width, size->height);
                }

                for (auto& m : m_modules) {
                    m->OnEvent(e);
                }
            }

            // Update the application clock
            m_Clock.Tick(NowSeconds());

            // Fixed update - Execute time-dependent simulation logic at a constant timestep.
            // Used for physics and other systems that require consistent update intervals
            while (m_Clock.ConsumeFixedStep()) {
                for (auto& m : m_modules) {
                    m->OnFixedUpdate(m_Clock.GetFixedStep());
                }
            }

            // Variable update - Execute application and gameplay logic once per frame
            // Uses delta time to keep behaviour consistent across different frame rates
            for (auto& m : m_modules) {
                m->OnUpdate(m_Clock.GetDeltaTime());
            }

            // Present the rendered frame
            // Swap the front and back buffers to display the completed frame
            m_window->SwapBuffers();
            Log::Trace("FRAME END");
        }

        // Shut down all modules in reverse startup order
        // Ensures dependent modules are cleaned up before the modules they rely on
        for (auto it = m_modules.rbegin(); it != m_modules.rend(); ++it) {
            (*it)->OnShutdown();
        }

        m_running = false;
        // Release the window and its associated resources
        m_window.reset();
        return 0;
    }

    const Input& Application::GetInput() const {
        NE_ASSERT(m_window, "GetInput: the window only exists during Run()");
        return m_window->GetInput();
    }
}