// Demonstrates tinylog severity levels, file-scoped kTag constants,
// per-tag runtime filtering, and ParseLogLevel().

#include "tinylog/Log.h"

#include <cstdio>

static constexpr const char* kAppTag = "App";
static constexpr const char* kNetTag = "Net";

int main()
{
    // Default global level is Info
    LOG_I(kAppTag, "Starting up (default level = %s)", tinylog::LogLevelName(tinylog::LogGetLevel("*")));
    LOG_D(kAppTag, "This debug line is hidden at Info level");
    LOG_W(kNetTag, "Retrying connection (attempt %d)", 1);
    LOG_E(kNetTag, "Timeout after %u ms", 2500u);

    // Enable Debug logging for a single tag without affecting the rest of the app
    tinylog::LogSetLevel(kNetTag, tinylog::LogLevel::Debug);
    LOG_D(kNetTag, "Now visible: socket fd=%d connected", 4);
    LOG_D(kAppTag, "Still hidden because App remains at Info");

    // Parse a level string (e.g. from CLI flag or HTTP API)
    tinylog::LogLevel parsed = tinylog::LogLevel::Info;
    if (tinylog::ParseLogLevel("verbose", parsed))
    {
        tinylog::LogSetLevel("*", parsed);
        LOG_V(kAppTag, "Verbose tracing enabled globally");
    }

    return 0;
}
