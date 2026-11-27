#include "tinylog/Log.h"

#include <cstdio>
#include <string>

namespace
{
    int g_checks = 0;
    int g_failures = 0;

    void Check(const char* name, bool ok)
    {
        ++g_checks;
        if (ok)
        {
            std::printf("  ok   %s\n", name);
        }
        else
        {
            ++g_failures;
            std::printf("  FAIL %s\n", name);
        }
    }
}

int main()
{
    tinylog::LogLevel lvl = tinylog::LogLevel::None;

    Check("ParseLogLevel parses all valid names and single letters case-insensitively",
          tinylog::ParseLogLevel("ERROR", lvl) && lvl == tinylog::LogLevel::Error &&
          tinylog::ParseLogLevel("err", lvl) && lvl == tinylog::LogLevel::Error &&
          tinylog::ParseLogLevel("warn", lvl) && lvl == tinylog::LogLevel::Warn &&
          tinylog::ParseLogLevel("warning", lvl) && lvl == tinylog::LogLevel::Warn &&
          tinylog::ParseLogLevel("I", lvl) && lvl == tinylog::LogLevel::Info &&
          tinylog::ParseLogLevel("Debug", lvl) && lvl == tinylog::LogLevel::Debug &&
          tinylog::ParseLogLevel("v", lvl) && lvl == tinylog::LogLevel::Verbose &&
          tinylog::ParseLogLevel("off", lvl) && lvl == tinylog::LogLevel::None);

    Check("ParseLogLevel rejects null, empty, and unknown strings",
          !tinylog::ParseLogLevel(nullptr, lvl) &&
          !tinylog::ParseLogLevel("", lvl) &&
          !tinylog::ParseLogLevel("bogus", lvl) &&
          !tinylog::ParseLogLevel("very_long_invalid_level_name", lvl));

    Check("LogLevelName and LogLevelChar round-trip",
          std::string(tinylog::LogLevelName(tinylog::LogLevel::Error)) == "error" &&
          std::string(tinylog::LogLevelName(tinylog::LogLevel::Warn)) == "warn" &&
          std::string(tinylog::LogLevelName(tinylog::LogLevel::Info)) == "info" &&
          std::string(tinylog::LogLevelName(tinylog::LogLevel::Debug)) == "debug" &&
          std::string(tinylog::LogLevelName(tinylog::LogLevel::Verbose)) == "verbose" &&
          tinylog::LogLevelChar(tinylog::LogLevel::Error) == 'E' &&
          tinylog::LogLevelChar(tinylog::LogLevel::Debug) == 'D');

    tinylog::LogSetLevel("*", tinylog::LogLevel::Warn);
    tinylog::LogSetLevel("Net", tinylog::LogLevel::Debug);
    Check("LogSetLevel/LogGetLevel tracks default and per-tag overrides",
          tinylog::LogGetLevel("*") == tinylog::LogLevel::Warn &&
          tinylog::LogGetLevel("App") == tinylog::LogLevel::Warn &&
          tinylog::LogGetLevel("Net") == tinylog::LogLevel::Debug);

    tinylog::LogSetLevel("*", tinylog::LogLevel::Info);
    Check("Setting global * resets per-tag overrides",
          tinylog::LogGetLevel("Net") == tinylog::LogLevel::Info);

    std::printf("\n%d check(s), %d failed\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
