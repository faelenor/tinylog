#pragma once

#include <cctype>
#include <cstdarg>
#include <cstdint>
#include <cstring>

// Portable structured logging facade (severity levels, category tags, runtime filtering).
// - On ESP-IDF: backed by esp_log (src/platform/espidf/Log.cpp), giving timestamps,
//   ANSI colors, per-tag runtime levels via esp_log_level_set(), and unified formatting
//   with ESP-IDF drivers.
// - On host / POSIX: backed by src/platform/posix/Log.cpp or a custom test sink.

#ifndef TINYLOG_COMPILE_LEVEL
#ifdef PENDANT_DEBUG_LOG
#define TINYLOG_COMPILE_LEVEL 5
#else
#define TINYLOG_COMPILE_LEVEL 4
#endif
#endif

namespace tinylog
{
    enum class LogLevel : uint8_t
    {
        None    = 0,
        Error   = 1,
        Warn    = 2,
        Info    = 3,
        Debug   = 4,
        Verbose = 5,
    };

    void LogWrite(LogLevel level, const char* tag, const char* fmt, ...)
        __attribute__((format(printf, 3, 4)));

    void LogSetLevel(const char* tag, LogLevel level);
    LogLevel LogGetLevel(const char* tag);

    inline const char* LogLevelName(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::None:    return "none";
            case LogLevel::Error:   return "error";
            case LogLevel::Warn:    return "warn";
            case LogLevel::Info:    return "info";
            case LogLevel::Debug:   return "debug";
            case LogLevel::Verbose: return "verbose";
        }
        return "info";
    }

    inline char LogLevelChar(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::None:    return 'N';
            case LogLevel::Error:   return 'E';
            case LogLevel::Warn:    return 'W';
            case LogLevel::Info:    return 'I';
            case LogLevel::Debug:   return 'D';
            case LogLevel::Verbose: return 'V';
        }
        return 'I';
    }

    inline bool ParseLogLevel(const char* text, LogLevel& out)
    {
        if (text == nullptr || text[0] == '\0')
        {
            return false;
        }

        char lower[12] = {};
        size_t len = 0;
        for (; text[len] != '\0' && len < sizeof(lower) - 1; ++len)
        {
            lower[len] = static_cast<char>(std::tolower(static_cast<unsigned char>(text[len])));
        }
        if (text[len] != '\0')
        {
            return false;
        }

        if (std::strcmp(lower, "none") == 0 || std::strcmp(lower, "n") == 0 || std::strcmp(lower, "off") == 0)
        {
            out = LogLevel::None;
            return true;
        }
        if (std::strcmp(lower, "error") == 0 || std::strcmp(lower, "err") == 0 || std::strcmp(lower, "e") == 0)
        {
            out = LogLevel::Error;
            return true;
        }
        if (std::strcmp(lower, "warn") == 0 || std::strcmp(lower, "warning") == 0 || std::strcmp(lower, "w") == 0)
        {
            out = LogLevel::Warn;
            return true;
        }
        if (std::strcmp(lower, "info") == 0 || std::strcmp(lower, "i") == 0)
        {
            out = LogLevel::Info;
            return true;
        }
        if (std::strcmp(lower, "debug") == 0 || std::strcmp(lower, "dbg") == 0 || std::strcmp(lower, "d") == 0)
        {
            out = LogLevel::Debug;
            return true;
        }
        if (std::strcmp(lower, "verbose") == 0 || std::strcmp(lower, "v") == 0)
        {
            out = LogLevel::Verbose;
            return true;
        }
        return false;
    }
}

#define LOG_E(tag, ...) \
    do { if constexpr (TINYLOG_COMPILE_LEVEL >= 1) ::tinylog::LogWrite(::tinylog::LogLevel::Error,   tag, __VA_ARGS__); } while (0)
#define LOG_W(tag, ...) \
    do { if constexpr (TINYLOG_COMPILE_LEVEL >= 2) ::tinylog::LogWrite(::tinylog::LogLevel::Warn,    tag, __VA_ARGS__); } while (0)
#define LOG_I(tag, ...) \
    do { if constexpr (TINYLOG_COMPILE_LEVEL >= 3) ::tinylog::LogWrite(::tinylog::LogLevel::Info,    tag, __VA_ARGS__); } while (0)
#define LOG_D(tag, ...) \
    do { if constexpr (TINYLOG_COMPILE_LEVEL >= 4) ::tinylog::LogWrite(::tinylog::LogLevel::Debug,   tag, __VA_ARGS__); } while (0)
#define LOG_V(tag, ...) \
    do { if constexpr (TINYLOG_COMPILE_LEVEL >= 5) ::tinylog::LogWrite(::tinylog::LogLevel::Verbose, tag, __VA_ARGS__); } while (0)
