cmake_minimum_required(VERSION 3.16)
project(tinylog VERSION 0.1.0 LANGUAGES CXX)

option(TINYLOG_PLATFORM_ESPIDF "Build ESP-IDF esp_log backend" OFF)
option(TINYLOG_PLATFORM_POSIX  "Build portable POSIX/stderr backend" ON)
option(TINYLOG_BUILD_TESTS     "Build tinylog unit tests" ${PROJECT_IS_TOP_LEVEL})
option(TINYLOG_BUILD_EXAMPLES  "Build tinylog examples"   OFF)

add_library(tinylog STATIC)
add_library(tinylog::tinylog ALIAS tinylog)

if(TINYLOG_PLATFORM_ESPIDF)
    target_sources(tinylog PRIVATE src/platform/espidf/Log.cpp)
elseif(TINYLOG_PLATFORM_POSIX)
    target_sources(tinylog PRIVATE src/platform/posix/Log.cpp)
endif()

target_include_directories(tinylog PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(tinylog PUBLIC cxx_std_20)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tinylog PRIVATE -Wall -Wextra)
endif()

if(TINYLOG_BUILD_TESTS AND NOT TINYLOG_PLATFORM_ESPIDF)
    enable_testing()
    add_executable(tinylog_test tests/tinylog_test.cpp)
    target_link_libraries(tinylog_test PRIVATE tinylog::tinylog)
    add_test(NAME tinylog_test COMMAND tinylog_test)
endif()

if(TINYLOG_BUILD_EXAMPLES AND NOT TINYLOG_PLATFORM_ESPIDF)
    add_executable(tinylog_basic_logging examples/basic_logging.cpp)
    target_link_libraries(tinylog_basic_logging PRIVATE tinylog::tinylog)
endif()
