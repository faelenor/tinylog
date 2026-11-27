# tinylog

Lightweight, portable C++20 structured logging facade with severity levels, category tags, compile-time stripping, and per-tag runtime filtering.

## Usage

```cpp
#include "tinylog/Log.h"

static constexpr const char* kTag = "App";

LOG_E(kTag, "init failed (%d)", err);
LOG_W(kTag, "retrying...");
LOG_I(kTag, "ready");
LOG_D(kTag, "detail %u", count);
LOG_V(kTag, "raw frame");
```

## Backends

- **ESP-IDF (`src/platform/espidf/Log.cpp`):** Delegates to `esp_log_write()` and `esp_log_level_set()`/`esp_log_level_get()`, giving timestamps, ANSI colors, per-tag runtime filtering, and unified formatting with ESP-IDF drivers.
- **POSIX (`src/platform/posix/Log.cpp`):** Standard C++20 `steady_clock` timestamps and thread-safe per-tag filtering to `stderr`.
- **Custom / Tests:** Supply your own `tinylog::LogWrite`, `tinylog::LogSetLevel`, and `tinylog::LogGetLevel` symbols.

## Build & Test

```sh
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
