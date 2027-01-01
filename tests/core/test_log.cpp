#include <doctest/doctest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "NoEngine/Core/Log/Log.h"
#include "NoEngine/Core/Log/Sinks/FileSink.h"
#include "NoEngine/Core/Log/Sinks/MemorySink.h"

using namespace NoEngine;

namespace {
    // Log keeps its sinks in static storage and has no RemoveSink, so register one shared capture sink
    // once and clear it at the start of every test.
    MemorySink& Capture() {
        static std::shared_ptr<MemorySink> sink = [] {
            auto s = std::make_shared<MemorySink>();
            Log::AddSink(s);
            return s;
        }();
        return *sink;
    }

    struct Fixture {
        Fixture() {
            Capture().ClearLogs();
            Log::SetLevel(LogLevel::Trace);
        }
        ~Fixture() { Log::SetLevel(LogLevel::Info); }
    };
}

TEST_CASE("messages reach the sinks with the right level") {
    Fixture f;
    Log::Trace("t");
    Log::Info("i");
    Log::Warn("w");
    Log::Error("e");

    const auto& messages = Capture().GetMessages();
    CAPTURE(Capture().GetCount());
    CAPTURE(Capture().GetHead());
    REQUIRE(messages.size() == 4);
    CHECK(messages[0].level == LogLevel::Trace);
    CHECK(messages[1].level == LogLevel::Info);
    CHECK(messages[2].level == LogLevel::Warn);
    CHECK(messages[3].level == LogLevel::Error);
}

TEST_CASE("the global level drops anything below it") {
    Fixture f;
    Log::SetLevel(LogLevel::Warn);
    Log::Trace("no");
    Log::Info("no");
    Log::Warn("yes");
    Log::Error("yes");

    const auto& messages = Capture().GetMessages();
    REQUIRE(messages.size() == 2);
    CHECK(messages[0].level == LogLevel::Warn);
    CHECK(messages[1].level == LogLevel::Error);
}

TEST_CASE("messages are formatted with std::format syntax") {
    Fixture f;
    Log::Info("player {} has {} hp ({:.1f}%)", "Ada", 42, 87.5);

    const auto& messages = Capture().GetMessages();
    REQUIRE(messages.size() == 1);
    CHECK(messages[0].message == "player Ada has 42 hp (87.5%)");
}

TEST_CASE("every message has a timestamp") {
    Fixture f;
    const auto before = std::chrono::system_clock::now();
    Log::Info("x");
    const auto after = std::chrono::system_clock::now();

    const auto& messages = Capture().GetMessages();
    REQUIRE(messages.size() == 1);
    CHECK(messages[0].timestamp >= before);
    CHECK(messages[0].timestamp <= after);
}

TEST_CASE("ClearLogs empties a MemorySink") {
    Fixture f;
    Log::Info("a");
    Log::Info("b");
    REQUIRE(Capture().GetMessages().size() == 2);
    Capture().ClearLogs();
    CHECK(Capture().GetMessages().empty());
}

TEST_CASE("a MemorySink stores messages in order") {
    MemorySink sink;
    for (int i = 0; i < 3; ++i) {
        LogMessage m;
        m.level = LogLevel::Info;
        m.message = std::to_string(i);
        sink.Write(m);
    }
    const auto& messages = sink.GetMessages();
    REQUIRE(messages.size() == 3);
    CHECK(messages[0].message == "0");
    CHECK(messages[2].message == "2");
}

TEST_CASE("a FileSink writes level and text to the file") {
    const auto path = std::filesystem::temp_directory_path() / "noengine_test_filesink.log";
    std::filesystem::remove(path);
    {
        FileSink sink(path, false);
        REQUIRE(sink.IsOpen());

        LogMessage info;
        info.level = LogLevel::Info;
        info.timestamp = std::chrono::system_clock::now();
        info.message = "hello file";
        sink.Write(info);

        LogMessage error;
        error.level = LogLevel::Error;
        error.timestamp = std::chrono::system_clock::now();
        error.message = "something broke";
        sink.Write(error);
    }

    std::ifstream in(path);
    std::stringstream contents;
    contents << in.rdbuf();
    const std::string text = contents.str();

    CHECK(text.find("[INFO] hello file") != std::string::npos);
    CHECK(text.find("[ERROR] something broke") != std::string::npos);
    CHECK(text.find('[') == 0); // starts with the timestamp bracket

    in.close();
    std::filesystem::remove(path);
}

TEST_CASE("a FileSink appends by default") {
    const auto path = std::filesystem::temp_directory_path() / "noengine_test_filesink_append.log";
    std::filesystem::remove(path);

    auto writeOne = [&](const char* text) {
        FileSink sink(path);
        LogMessage m;
        m.level = LogLevel::Info;
        m.timestamp = std::chrono::system_clock::now();
        m.message = text;
        sink.Write(m);
    };
    writeOne("first");
    writeOne("second");

    std::ifstream in(path);
    std::stringstream contents;
    contents << in.rdbuf();
    CHECK(contents.str().find("first") != std::string::npos);
    CHECK(contents.str().find("second") != std::string::npos);

    in.close();
    std::filesystem::remove(path);
}

TEST_CASE("a FileSink that cannot open its file reports it and does not crash") {
    FileSink sink(std::filesystem::temp_directory_path() / "noengine_no_such_dir_xyz" / "x.log");
    CHECK_FALSE(sink.IsOpen());
    LogMessage m;
    m.level = LogLevel::Error;
    m.timestamp = std::chrono::system_clock::now();
    m.message = "ignored";
    CHECK_NOTHROW(sink.Write(m));
}
