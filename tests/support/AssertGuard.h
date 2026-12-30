#pragma once
#include <string>

#include "NoEngine/Core/Assert.h"

// Test helpers for code that uses NE_ASSERT.
// Only useful when NE_ASSERTS_ENABLED is 1 (Debug builds); wrap uses in #if NE_ASSERTS_ENABLED.
namespace NoEngine::TestSupport {

    // Thrown by ThrowingAssertHandler so doctest can catch a failed assert instead of the program aborting.
    struct AssertFailure {
        std::string expression;
    };

    inline void ThrowingAssertHandler(const AssertInfo& info) {
        throw AssertFailure{info.expression};
    }

    // Installs the throwing handler for the current scope and restores the previous one afterwards.
    class ScopedThrowingAsserts {
    public:
        ScopedThrowingAsserts() : m_Previous(SetAssertHandler(&ThrowingAssertHandler)) {}
        ~ScopedThrowingAsserts() { SetAssertHandler(m_Previous); }
        ScopedThrowingAsserts(const ScopedThrowingAsserts&) = delete;
        ScopedThrowingAsserts& operator=(const ScopedThrowingAsserts&) = delete;

    private:
        AssertHandler m_Previous;
    };

} // namespace NoEngine::TestSupport
