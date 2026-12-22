#pragma once
#include <cstdlib> 

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <csignal>
#endif

// Config
// Asserts are on in Debug builds and off in Release (CMake defines NDEBUG for Release). Override by defining NE_ASSERTS_ENABLED to 0 or 1 yourself.
#ifndef NE_ASSERTS_ENABLED
#ifdef NDEBUG
#define NE_ASSERTS_ENABLED 0
#else
#define NE_ASSERTS_ENABLED 1
#endif
#endif

// Stop the debugger on the failing line
#if defined(_MSC_VER)
#define NE_DEBUG_BREAK() __debugbreak()
#else
#define NE_DEBUG_BREAK() std::raise(SIGTRAP)
#endif

// Tell the compiler a path can never run (Release only)
#if defined(_MSC_VER)
#define NE_ASSUME_UNREACHABLE() __assume(0)
#else
#define NE_ASSUME_UNREACHABLE() __builtin_unreachable()
#endif

namespace NoEngine {

    // Everything known about a failed assert.
    struct AssertInfo {
        const char* expression;   // the condition as text, e.g. "index < size"
        const char* message;      // your explanation, or "" if none
        const char* file;
        int         line;
        const char* function;
    };

    // A handler receives the failure report. The default one prints it.
    // Tests replace it (e.g. with one that throws) so they can check that bad
    // usage is caught without killing the test program.
    using AssertHandler = void (*)(const AssertInfo&);

    // Install a handler; returns the previous one (nullptr = the default).
    // Pass nullptr to go back to the default.
    AssertHandler SetAssertHandler(AssertHandler handler);

    // Called by the macros below. Don't call this directly.
    void ReportAssertFailure(const AssertInfo& info);

    namespace Detail {
        // Lets NE_ASSERT(cond) and NE_ASSERT(cond, "message") both work.
        constexpr const char* AssertMessage(const char* message = "") { return message; }
    }

} // namespace NoEngine

// ---- The macros ------------------------------------------------------------
#if NE_ASSERTS_ENABLED

    // Bug check: "this must be true or my code is wrong".
#define NE_ASSERT(cond, ...)                                                   \
        do {                                                                       \
            if (!(cond)) [[unlikely]] {                                            \
                ::NoEngine::ReportAssertFailure({ #cond,                           \
                    ::NoEngine::Detail::AssertMessage(__VA_ARGS__),                \
                    __FILE__, __LINE__, __func__ });                               \
                NE_DEBUG_BREAK();                                                  \
                std::abort();                                                      \
            }                                                                      \
        } while (false)

    // Like NE_ASSERT, but the expression is ALWAYS evaluated, even in Release.
    // Use it when the condition does real work, e.g. NE_VERIFY(DoThing(), "...").
#define NE_VERIFY(cond, ...) NE_ASSERT(cond, __VA_ARGS__)

// "This line can never run." For switch defaults and similar.
#define NE_UNREACHABLE(...)                                                    \
        do {                                                                       \
            ::NoEngine::ReportAssertFailure({ "unreachable code reached",          \
                ::NoEngine::Detail::AssertMessage(__VA_ARGS__),                    \
                __FILE__, __LINE__, __func__ });                                   \
            NE_DEBUG_BREAK();                                                      \
            std::abort();                                                          \
        } while (false)

#else

    // Release: the condition is NOT evaluated. sizeof() only keeps variables
    // that are used solely inside asserts from triggering "unused" warnings.
#define NE_ASSERT(cond, ...)  ((void)sizeof(!(cond)))
#define NE_VERIFY(cond, ...)  ((void)(cond))
#define NE_UNREACHABLE(...)   NE_ASSUME_UNREACHABLE()

#endif