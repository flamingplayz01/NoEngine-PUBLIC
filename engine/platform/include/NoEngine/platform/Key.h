#pragma once
#include <cstdint>

namespace NoEngine {

    // Engine-owned key identifiers. These are NOT SDL values: Window.cpp translates SDL scancodes into these, so SDL never leaks out of platform
    // Keys are named by physical position (like SDL scancodes), so WASD stays in the same place on any keyboard layout
    enum class Key : std::uint8_t {
        Unknown = 0,

        // Letters
        A, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

        // Top-row digits
        Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,

        // Function keys
        F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

        // Control keys
        Space, Enter, Escape, Tab, Backspace, Delete, Insert,
        Home, End, PageUp, PageDown, CapsLock,

        // Arrows
        Left, Right, Up, Down,

        // Modifiers
        LeftShift, RightShift,
        LeftCtrl, RightCtrl,
        LeftAlt, RightAlt,

        // Punctuation
        Minus, Equals, LeftBracket, RightBracket, Backslash,
        Semicolon, Apostrophe, Grave, Comma, Period, Slash,

        Count   // not a real key: the number of keys, used to size arrays
    };

    enum class MouseButton : std::uint8_t {
        Left = 0,
        Middle,
        Right,
        X1,      // side buttons
        X2,
        Count
    };

}