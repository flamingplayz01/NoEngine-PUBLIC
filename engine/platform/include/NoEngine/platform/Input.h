#pragma once
#include <array>
#include <cstddef>
#include "NoEngine/platform/Key.h"
#include "NoEngine/core/Math.h"

namespace NoEngine {
    class Window;

    // Read-only state of the keyboard and mouse. Only Window can change it.
    class Input {
    public:
        // Keyboard
        bool IsKeyDown(Key key) const { return m_keyDown[Index(key)]; } // held right now
        bool WasKeyPressed(Key key) const { return m_keyPressed[Index(key)]; } // went down this frame
        bool WasKeyReleased(Key key) const { return m_keyReleased[Index(key)]; } // went up this frame

        // Mouse
        bool IsMouseDown(MouseButton b) const { return m_mouseDown[Index(b)]; }
        bool WasMousePressed(MouseButton b) const { return m_mousePressed[Index(b)]; }
        bool WasMouseReleased(MouseButton b) const { return m_mouseReleased[Index(b)]; }
        Vec2 MousePosition() const { return m_mousePos; }
        Vec2 MouseDelta() const { return m_mouseDelta; } // movement this frame
        float ScrollDelta() const { return m_scroll; } // wheel this frame

    private:
        friend class Window; // only the window feeds input in

        void BeginFrame(); // clears the "this frame" flags
        void OnKey(Key key, bool down);
        void OnMouseButton(MouseButton button, bool down);
        void OnMouseMove(Vec2 position, Vec2 delta);
        void OnScroll(float amount);

        static constexpr std::size_t Index(Key k) { return static_cast<std::size_t>(k); }
        static constexpr std::size_t Index(MouseButton b) { return static_cast<std::size_t>(b); }

        static constexpr std::size_t kKeyCount = static_cast<std::size_t>(Key::Count);
        static constexpr std::size_t kMouseCount = static_cast<std::size_t>(MouseButton::Count);

        std::array<bool, kKeyCount>   m_keyDown{}, m_keyPressed{}, m_keyReleased{};
        std::array<bool, kMouseCount> m_mouseDown{}, m_mousePressed{}, m_mouseReleased{};
        Vec2 m_mousePos{ 0.0f };
        Vec2 m_mouseDelta{ 0.0f };
        float m_scroll = 0.0f;
    };

}