
cmake_minimum_required(VERSION 3.16)

project(
    LinuxPerformanceProfiler
    VERSION 0.1.0
    DESCRIPTION "Linux process and system performance profiler"
    LANGUAGES CXX
)

find_package(SQLite3 REQUIRED)

# --------------------------------------------------
# Core library
# --------------------------------------------------

add_library(
    profiler_core
    src/process/ProcessLauncher.cpp
    src/process/ProcfsReader.cpp
    src/process/ProcessMonitor.cpp
    src/process/CpuUsageCalculator.cpp
    src/storage/sqlite/SQLiteConnection.cpp
    src/storage/sqlite/SQLiteStatement.cpp
    src/storage/sqlite/SQLiteMetricsRepository.cpp
    src/application/ProfilerService.cpp
)

target_include_directories(
    profiler_core
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(
    profiler_core
    PUBLIC
    cxx_std_17
)

set_target_properties(
    profiler_core
    PROPERTIES
    CXX_EXTENSIONS OFF
)

target_link_libraries(
    profiler_core
    PRIVATE
    SQLite::SQLite3
)

# --------------------------------------------------
# Compiler warnings
# --------------------------------------------------

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(
        profiler_core
        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# --------------------------------------------------
# Main application
# --------------------------------------------------

add_executable(
    profiler
    src/main.cpp
)

target_link_libraries(
    profiler
    PRIVATE
    profiler_core
    SQLite::SQLite3
)

# --------------------------------------------------
# Tests
# --------------------------------------------------

enable_testing()

add_executable(
    procfs_reader_tests
    tests/test_procfs_reader.cpp
)

target_link_libraries(
    procfs_reader_tests
    PRIVATE
    profiler_core
)

add_test(
    NAME ProcfsReaderTests
    COMMAND procfs_reader_tests
)

# ProcessMonitor tests

add_executable(
    process_monitor_tests
    tests/test_process_monitor.cpp
)

target_link_libraries(
    process_monitor_tests
    PRIVATE
    profiler_core
)

add_test(
    NAME ProcessMonitorTests
    COMMAND process_monitor_tests
)

# CpuUsageCalculator tests
add_executable(
    cpu_usage_calculator_tests
    tests/test_cpu_usage_calculator.cpp
)

target_link_libraries(
    cpu_usage_calculator_tests
    PRIVATE
    profiler_core
)

add_test(
    NAME CpuUsageCalculatorTests
    COMMAND cpu_usage_calculator_tests
)

add_executable(
    process_monitor_demo
    tests/process_monitor_demo.cpp
)

target_link_libraries(
    process_monitor_demo
    PRIVATE profiler_core
)

add_executable(
    sqlite_connection_tests
    tests/test_sqlite_connection.cpp
)

target_link_libraries(
    sqlite_connection_tests
    PRIVATE
    profiler_core
    SQLite::SQLite3
)

add_test(
    NAME SQLiteConnectionTests
    COMMAND sqlite_connection_tests
)