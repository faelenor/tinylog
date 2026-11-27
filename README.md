# tinylog

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](#building--testing)
[![Backends](https://img.shields.io/badge/backends-ESP--IDF%20%7C%20POSIX-informational.svg)](#backends)
[![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen.svg)](#key-features)

Lightweight, portable C++20 structured logging facade with severity levels, category tags, compile-time stripping, and per-tag runtime filtering.

```mermaid
flowchart LR
    Code["LOG_E / LOG_W / LOG_I / LOG_D / LOG_V"] --> Facade["tinylog/Log.h"]
    Facade -->|ESP-IDF| IDF["esp_log_write + esp_log_level_set"]
    Facade -->|Desktop / POSIX| POSIX["steady_clock + stderr + tag map"]
    Facade -->|Unit Tests| Test["Custom LogWrite sink"]
```

---

## Key Features

- **Portable zero-dependency header (`tinylog/Log.h`)** — write library code once without pulling in ESP-IDF headers.
- **Native ESP-IDF integration** — `src/platform/espidf/Log.cpp` delegates directly to `esp_log_write()` and `esp_log_level_set()`, giving timestamps, ANSI colors, per-tag runtime filtering, and unified formatting with ESP-IDF drivers.
- **Zero-cost compile-time stripping** — configure `TINYLOG_COMPILE_LEVEL` (default `4` = Debug, `5` = Verbose) to eliminate lower-severity calls via `if constexpr`.
- **Runtime per-tag filtering & parsing** — `LogSetLevel(tag, level)`, `LogGetLevel(tag)`, `ParseLogLevel("debug", out)`, `LogLevelName()`, and `LogLevelChar()` for CLI/HTTP log controls.

## Quick Start

```cpp
#include "tinylog/Log.h"

static constexpr const char* kTag = "Wifi";

LOG_I(kTag, "connected ip=%s rssi=%d dBm", ip, rssi);
LOG_W(kTag, "link lost, reconnecting");
LOG_E(kTag, "esp_wifi_start failed (%d)", err);
LOG_D(kTag, "scan found %u APs", count);

// Adjust verbosity live at runtime (globally or per tag)
tinylog::LogSetLevel("Wifi", tinylog::LogLevel::Debug);
```

## Examples

- **[`examples/basic_logging.cpp`](examples/basic_logging.cpp)** — demonstrates severity levels, file-scoped `kTag` constants, per-tag runtime filtering, and `ParseLogLevel()`.

```sh
cmake -S . -B build -DTINYLOG_BUILD_EXAMPLES=ON
cmake --build build
./build/tinylog_basic_logging
```

Sample output:
```text
I (0) App: Starting up (default level = info)
W (0) Net: Retrying connection (attempt 1)
E (0) Net: Timeout after 2500 ms
D (0) Net: Now visible: socket fd=4 connected
```

## Backends

| Backend | Source | Target |
|---|---|---|
| **ESP-IDF** | `src/platform/espidf/Log.cpp` | ESP32 / ESP-IDF (`-DTINYLOG_PLATFORM_ESPIDF=ON`) |
| **POSIX** | `src/platform/posix/Log.cpp` | macOS / Linux / desktop (`-DTINYLOG_PLATFORM_POSIX=ON`, default) |
| **Custom** | Supply `tinylog::LogWrite`, `LogSetLevel`, `LogGetLevel` | Unit tests / bare-metal sinks |

## Building & Testing

```sh
cmake -S . -B build -DTINYLOG_BUILD_TESTS=ON -DTINYLOG_BUILD_EXAMPLES=ON
cmake --build build
ctest --test-dir build --output-on-failure
```
