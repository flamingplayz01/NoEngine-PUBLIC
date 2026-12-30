#pragma once 
#include "Key.h"
#include <variant>

namespace NoEngine {
	// SDL Window + Input Events
	struct WindowCloseEvent {};
	struct WindowResizeEvent { int width;  int height; };
	struct KeyEvent { Key key;    bool pressed; bool repeat; };
	struct MouseButtonEvent { MouseButton button; bool pressed; };
	struct MouseMoveEvent { float x; float y; };
	struct MouseScrollEvent { float delta; };

	// Global single type
	using Event = std::variant<
		WindowCloseEvent, WindowResizeEvent, KeyEvent,
		MouseButtonEvent, MouseMoveEvent, MouseScrollEvent
	>;
}