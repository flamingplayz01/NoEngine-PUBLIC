#include "NoEngine/platform/Window.h"
#include "NoEngine/Core/Log/Log.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <glad/gl.h>

namespace NoEngine {
	std::unique_ptr<Window> Window::Create(const WindowDesc& desc)
	{
		auto window = std::make_unique<Window>();
		window->m_Title = desc.title;

		if (!SDL_Init(SDL_INIT_VIDEO)) {
			Log::Error("Could not initialize SDL: {}", SDL_GetError());
			return nullptr;
		}

		// Set Opengl versions and settings
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

		// Create SDL Window
		SDL_WindowFlags flags = SDL_WINDOW_OPENGL;
		if (desc.resizable) {
			flags |= SDL_WINDOW_RESIZABLE;
		}

		window->m_Window = SDL_CreateWindow(desc.title.c_str(), desc.width, desc.height, flags);
		if (!window->m_Window) {
			Log::Error("Could not create window: {}", SDL_GetError());
			return nullptr;
		}

		// Just incase false window size - could change after
		SDL_GetWindowSize(window->m_Window, &window->m_Width, &window->m_Height);

		// Create Opengl Context
		window->m_GlContext = SDL_GL_CreateContext(window->m_Window);
		if (window->m_GlContext == nullptr) {
			Log::Error("Could not create OpenGL context: {}", SDL_GetError());
			SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create OpenGL context: %s\n", SDL_GetError());
			return nullptr; // OPENGL failed, dont send window
		}

		// Initialize GLAD after the OpenGL context has been created
		if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
			Log::Error("Failed to initialize GLAD!");
			return nullptr; // glad failed, dont send window
		}

		// Set V-Sync (Swap interval)
		if (!SDL_GL_SetSwapInterval(desc.vsync ? 1 : 0)) {
			Log::Warn("Warning: Unable to enable VSync: {}", SDL_GetError());
		}

		// Make the OpenGL context current
		SDL_GL_MakeCurrent(window->m_Window, window->m_GlContext);

		// Let opengl know viewport size (so let opengl get entire window)
		glViewport(0, 0, window->m_Width, window->m_Height);

		return window;
	}
	Window::~Window()
	{
		if (m_GlContext) {
			SDL_GL_DestroyContext(m_GlContext);
			m_GlContext = nullptr;
		}
		if (m_Window) {
			SDL_DestroyWindow(m_Window);
			m_Window = nullptr;
		}
		SDL_Quit();
		Log::Trace("Window & OpenGL Terminated");
	}

	NoEngine::Key static TranslateKey(SDL_Scancode sc) {
		using NoEngine::Key;
		// Letters, digits 1-9 and F1-F12 are contiguous in both SDL and your enum
		if (sc >= SDL_SCANCODE_A && sc <= SDL_SCANCODE_Z) {
			return static_cast<Key>(static_cast<int>(Key::A) + (sc - SDL_SCANCODE_A));
		}
		if (sc >= SDL_SCANCODE_1 && sc <= SDL_SCANCODE_9) {
			return static_cast<Key>(static_cast<int>(Key::Num1) + (sc - SDL_SCANCODE_1));
		}	
		if (sc >= SDL_SCANCODE_F1 && sc <= SDL_SCANCODE_F12) {
			return static_cast<Key>(static_cast<int>(Key::F1) + (sc - SDL_SCANCODE_F1));
		}

		switch (sc) {
		case SDL_SCANCODE_0:            return Key::Num0;
		case SDL_SCANCODE_SPACE:        return Key::Space;
		case SDL_SCANCODE_RETURN:       return Key::Enter;
		case SDL_SCANCODE_ESCAPE:       return Key::Escape;
		case SDL_SCANCODE_TAB:          return Key::Tab;
		case SDL_SCANCODE_BACKSPACE:    return Key::Backspace;
		case SDL_SCANCODE_DELETE:       return Key::Delete;
		case SDL_SCANCODE_INSERT:       return Key::Insert;
		case SDL_SCANCODE_HOME:         return Key::Home;
		case SDL_SCANCODE_END:          return Key::End;
		case SDL_SCANCODE_PAGEUP:       return Key::PageUp;
		case SDL_SCANCODE_PAGEDOWN:     return Key::PageDown;
		case SDL_SCANCODE_CAPSLOCK:     return Key::CapsLock;
		case SDL_SCANCODE_LEFT:         return Key::Left;
		case SDL_SCANCODE_RIGHT:        return Key::Right;
		case SDL_SCANCODE_UP:           return Key::Up;
		case SDL_SCANCODE_DOWN:         return Key::Down;
		case SDL_SCANCODE_LSHIFT:       return Key::LeftShift;
		case SDL_SCANCODE_RSHIFT:       return Key::RightShift;
		case SDL_SCANCODE_LCTRL:        return Key::LeftCtrl;
		case SDL_SCANCODE_RCTRL:        return Key::RightCtrl;
		case SDL_SCANCODE_LALT:         return Key::LeftAlt;
		case SDL_SCANCODE_RALT:         return Key::RightAlt;
		case SDL_SCANCODE_MINUS:        return Key::Minus;
		case SDL_SCANCODE_EQUALS:       return Key::Equals;
		case SDL_SCANCODE_LEFTBRACKET:  return Key::LeftBracket;
		case SDL_SCANCODE_RIGHTBRACKET: return Key::RightBracket;
		case SDL_SCANCODE_BACKSLASH:    return Key::Backslash;
		case SDL_SCANCODE_SEMICOLON:    return Key::Semicolon;
		case SDL_SCANCODE_APOSTROPHE:   return Key::Apostrophe;
		case SDL_SCANCODE_GRAVE:        return Key::Grave;
		case SDL_SCANCODE_COMMA:        return Key::Comma;
		case SDL_SCANCODE_PERIOD:       return Key::Period;
		case SDL_SCANCODE_SLASH:        return Key::Slash;
		default:                        return Key::Unknown;
		}
	}

	std::span<const Event> Window::PollEvents()
	{
		m_events.clear();
		m_Input.BeginFrame(); // reset "this frame" flags first

		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			switch (e.type) {
			case SDL_EVENT_QUIT:
				m_shouldClose = true;
				m_events.push_back(WindowCloseEvent{});
				break;

			case SDL_EVENT_WINDOW_RESIZED:
				m_Width = e.window.data1;
				m_Height = e.window.data2;
				glViewport(0, 0, m_Width, m_Height);
				m_events.push_back(WindowResizeEvent{ m_Width, m_Height });
				break;

			case SDL_EVENT_KEY_DOWN:
			case SDL_EVENT_KEY_UP: {
				const Key key = TranslateKey(e.key.scancode);
				if (key == Key::Unknown) break;
				const bool down = (e.type == SDL_EVENT_KEY_DOWN);
				if (!e.key.repeat) m_Input.OnKey(key, down); // OS repeats don't count as new presses
				m_events.push_back(KeyEvent{ key, down, e.key.repeat });
				break;
			}

			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			case SDL_EVENT_MOUSE_BUTTON_UP: {
				const int b = e.button.button; // SDL: 1 = left ... 5 = X2
				if (b < 1 || b > 5) break;
				const auto button = static_cast<MouseButton>(b - 1);
				const bool down = (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
				m_Input.OnMouseButton(button, down);
				m_events.push_back(MouseButtonEvent{ button, down });
				break;
			}

			case SDL_EVENT_MOUSE_MOTION:
				m_Input.OnMouseMove({ e.motion.x, e.motion.y }, { e.motion.xrel, e.motion.yrel });
				m_events.push_back(MouseMoveEvent{ e.motion.x, e.motion.y });
				break;

			case SDL_EVENT_MOUSE_WHEEL:
				m_Input.OnScroll(e.wheel.y);
				m_events.push_back(MouseScrollEvent{ e.wheel.y });
				break;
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
		m_Title = title;
		SDL_SetWindowTitle(m_Window, m_Title.c_str());
	}
}