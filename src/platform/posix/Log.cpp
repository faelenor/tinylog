#include "tinylog/Log.h"

#include <chrono>
#include <cinttypes>
#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <string>
#include <unordered_map>

namespace tinylog
{
    namespace
    {
        struct State
        {
            std::mutex mtx;
            LogLevel defaultLevel = LogLevel::Info;
            std::unordered_map<std::string, LogLevel> tagLevels;
            std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        };

        State& GetState()
        {
            static State s;
            return s;
        }
    }

    void LogSetLevel(const char* tag, LogLevel level)
    {
        auto& s = GetState();
        std::lock_guard<std::mutex> lock(s.mtx);
        if (tag == nullptr || tag[0] == '\0' || std::strcmp(tag, "*") == 0)
        {
            s.defaultLevel = level;
            s.tagLevels.clear();
        }
        else
        {
            s.tagLevels[tag] = level;
        }
    }

    LogLevel LogGetLevel(const char* tag)
    {
        auto& s = GetState();
        std::lock_guard<std::mutex> lock(s.mtx);
        if (tag != nullptr && tag[0] != '\0' && std::strcmp(tag, "*") != 0)
        {
            auto it = s.tagLevels.find(tag);
            if (it != s.tagLevels.end())
            {
                return it->second;
            }
        }
        return s.defaultLevel;
    }

    void LogWrite(LogLevel level, const char* tag, const char* fmt, ...)
    {
        if (tag == nullptr || fmt == nullptr || level == LogLevel::None)
        {
            return;
        }
        if (static_cast<uint8_t>(level) > static_cast<uint8_t>(LogGetLevel(tag)))
        {
            return;
        }

        char msg[256];
        va_list args;
        va_start(args, fmt);
        std::vsnprintf(msg, sizeof(msg), fmt, args);
        va_end(args);

        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - GetState().start).count();

        std::fprintf(stderr, "%c (%" PRIu32 ") %s: %s\n",
                     LogLevelChar(level),
                     static_cast<uint32_t>(elapsed),
                     tag,
                     msg);
    }
}
