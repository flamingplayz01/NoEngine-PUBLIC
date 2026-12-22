#include "NoEngine/platform/Window.h"
#include "NoEngine/Core/Log/Log.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>

namespace NoEngine {
	std::unique_ptr<Window> Window::Create(const WindowDesc& desc)
	{
		auto window = std::make_unique<Window>();
		window->title = desc.title;

		SDL_Init(SDL_INIT_VIDEO);

		// Create SDL Window
		window->m_Window = SDL_CreateWindow(
			desc.title.c_str(),
			desc.width,
			desc.height,
			SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_MAXIMIZED
		);

		if (!window->m_Window) {
			Log::Error("Could not create window: %s\n", SDL_GetError());
			SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
			return nullptr;
		}

		// Just incase false window size - could change after
		SDL_GetWindowSize(window->m_Window, &window->m_Width, &window->m_Height);

		// OPENGL CONTEXT STUFF

		// GLAD AFTER OPENGL STUFF

		// Set V-Sync (Swap interval)

		// Make the OpenGL context current

		// Let opengl know viewport size (so let opengl get entire window)

		return window;
	}
	std::span<const Event> Window::PollEvents()
	{
		m_events.clear(); // clear events for current frame

		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			switch (e.type) {
			case SDL_EVENT_QUIT:
				m_shouldClose = true;
				m_events.push_back(WindowCloseEvent{});
				break;
			case SDL_EVENT_WINDOW_RESIZED: {
				m_Width = e.window.data1;
				m_Height = e.window.data2;
				m_events.push_back(WindowResizeEvent{ e.window.data1, e.window.data2 });
				break;
			}
		   }
		}

		return m_events;
	}
	void Window::SwapBuffers()
	{
		SDL_GL_SwapWindow(m_Window);
	}
	int Window::GetWidth() const
	{
		return m_Width;
	}
	int Window::GetHeight() const
	{
		return m_Height;
	}
	void Window::SetTitle(std::string_view title)
	{
		std::string s(title);
		SDL_SetWindowTitle(m_Window, s.c_str());
	}
}