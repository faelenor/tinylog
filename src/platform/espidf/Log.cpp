#include "tinylog/Log.h"

#include <cinttypes>
#include <cstdarg>
#include <cstdio>

#include "esp_log.h"

namespace tinylog
{
    namespace
    {
        esp_log_level_t ToEspLevel(LogLevel level)
        {
            switch (level)
            {
                case LogLevel::None:    return ESP_LOG_NONE;
                case LogLevel::Error:   return ESP_LOG_ERROR;
                case LogLevel::Warn:    return ESP_LOG_WARN;
                case LogLevel::Info:    return ESP_LOG_INFO;
                case LogLevel::Debug:   return ESP_LOG_DEBUG;
                case LogLevel::Verbose: return ESP_LOG_VERBOSE;
            }
            return ESP_LOG_INFO;
        }

        LogLevel FromEspLevel(esp_log_level_t level)
        {
            switch (level)
            {
                case ESP_LOG_NONE:    return LogLevel::None;
                case ESP_LOG_ERROR:   return LogLevel::Error;
                case ESP_LOG_WARN:    return LogLevel::Warn;
                case ESP_LOG_INFO:    return LogLevel::Info;
                case ESP_LOG_DEBUG:   return LogLevel::Debug;
                case ESP_LOG_VERBOSE: return LogLevel::Verbose;
            }
            return LogLevel::Info;
        }
    }

    void LogWrite(LogLevel level, const char* tag, const char* fmt, ...)
    {
        if (tag == nullptr || fmt == nullptr)
        {
            return;
        }

        const esp_log_level_t espLevel = ToEspLevel(level);
        if (espLevel == ESP_LOG_NONE || espLevel > esp_log_level_get(tag))
        {
            return;
        }

        char msg[224];
        va_list args;
        va_start(args, fmt);
        std::vsnprintf(msg, sizeof(msg), fmt, args);
        va_end(args);

        static constexpr const char* kFormats[] = {
            "",
            LOG_COLOR_E "E (%" PRIu32 ") %s: %s" LOG_RESET_COLOR "\n",
            LOG_COLOR_W "W (%" PRIu32 ") %s: %s" LOG_RESET_COLOR "\n",
            LOG_COLOR_I "I (%" PRIu32 ") %s: %s" LOG_RESET_COLOR "\n",
            LOG_COLOR_D "D (%" PRIu32 ") %s: %s" LOG_RESET_COLOR "\n",
            LOG_COLOR_V "V (%" PRIu32 ") %s: %s" LOG_RESET_COLOR "\n",
        };

        const uint8_t idx = static_cast<uint8_t>(level);
        if (idx >= 1 && idx <= 5)
        {
            esp_log_write(espLevel, tag, kFormats[idx], esp_log_timestamp(), tag, msg);
        }
    }

    void LogSetLevel(const char* tag, LogLevel level)
    {
        esp_log_level_set((tag != nullptr && tag[0] != '\0') ? tag : "*", ToEspLevel(level));
    }

    LogLevel LogGetLevel(const char* tag)
    {
        return FromEspLevel(esp_log_level_get((tag != nullptr && tag[0] != '\0') ? tag : "*"));
    }
}
