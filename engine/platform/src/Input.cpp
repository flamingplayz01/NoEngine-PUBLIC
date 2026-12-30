#include "NoEngine/platform/Input.h"

namespace NoEngine {

    void Input::BeginFrame() {
        m_keyPressed.fill(false);
        m_keyReleased.fill(false);
        m_mousePressed.fill(false);
        m_mouseReleased.fill(false);
        m_mouseDelta = Vec2(0.0f);
        m_scroll = 0.0f;
    }

    void Input::OnKey(Key key, bool down) {
        const auto i = Index(key);
        if (down) { if (!m_keyDown[i]) m_keyPressed[i] = true; }
        else { if (m_keyDown[i])  m_keyReleased[i] = true; }
        m_keyDown[i] = down;
    }

    void Input::OnMouseButton(MouseButton button, bool down) {
        const auto i = Index(button);
        if (down) { if (!m_mouseDown[i]) m_mousePressed[i] = true; }
        else { if (m_mouseDown[i])  m_mouseReleased[i] = true; }
        m_mouseDown[i] = down;
    }

    void Input::OnMouseMove(Vec2 position, Vec2 delta) {
        m_mousePos = position;
        m_mouseDelta += delta; // several motion events can arrive in one frame
    }

    void Input::OnScroll(float amount) { m_scroll += amount; }

}