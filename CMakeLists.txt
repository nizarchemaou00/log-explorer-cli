cmake_minimum_required(VERSION 3.16)
project(logtool VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ─── Main executable ─────────────────────────────────────────────────────────

add_executable(logtool
    src/main.cpp
    src/log_parser.cpp
    src/filter.cpp
    src/statistics.cpp
    src/exporter.cpp
    src/cli.cpp
)
target_include_directories(logtool PRIVATE src)

# ─── Tests (GoogleTest) ──────────────────────────────────────────────────────

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(logtool_tests
    tests/test_parser.cpp
    tests/test_filter.cpp
    tests/test_statistics.cpp
    tests/test_exporter.cpp
    src/log_parser.cpp
    src/filter.cpp
    src/statistics.cpp
    src/exporter.cpp
    src/cli.cpp
)
target_include_directories(logtool_tests PRIVATE src)
target_link_libraries(logtool_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(logtool_tests)
