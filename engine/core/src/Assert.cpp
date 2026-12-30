#include <NoEngine/Core/Assert.h>
#include <NoEngine/Core/Log/Log.h>

#include <atomic>
#include <cstdio>

namespace NoEngine {
    namespace {

        std::atomic<AssertHandler> g_handler{ nullptr };

        void DefaultHandler(const AssertInfo& info) {
            const char* message = (info.message && info.message[0]) ? info.message : "(none)";

            // Plain stderr first: this works even if the logging system is the thing that is broken.
            std::fprintf(stderr,
                "\n*** ASSERTION FAILED ***\n"
                "  Expression: %s\n"
                "  Message:    %s\n"
                "  Location:   %s:%d\n"
                "  Function:   %s\n\n",
                info.expression, message, info.file, info.line, info.function);
            std::fflush(stderr);

            // Also send it through Log so it reaches the file and memory sinks.
            // The guard stops an infinite loop if Log itself ever triggers an assert.
            thread_local bool inHandler = false;
            if (!inHandler) {
                inHandler = true;
                Log::Error("Assertion failed: {} | {} | {}:{} in {}",
                    info.expression, message, info.file, info.line, info.function);
                inHandler = false;
            }
        }

    } 

    AssertHandler SetAssertHandler(AssertHandler handler) {
        return g_handler.exchange(handler);
    }

    void ReportAssertFailure(const AssertInfo& info) {
        AssertHandler handler = g_handler.load();
        if (handler) handler(info);
        else         DefaultHandler(info);
    }
} 