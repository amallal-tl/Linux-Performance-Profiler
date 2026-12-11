
#include <chrono>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "profiler/process/CpuUsageCalculator.h"

namespace
{

void check(bool condition, const char* message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

profiler::ProcessMetrics createMetrics(
    pid_t pid,
    std::uint64_t userTicks,
    std::uint64_t systemTicks,
    std::uint64_t startTimeTicks,
    double timestampSeconds
)
{
    profiler::ProcessMetrics metrics;

    metrics.pid = pid;
    metrics.userCpuTicks = userTicks;
    metrics.systemCpuTicks = systemTicks;
    metrics.startTimeTicks = startTimeTicks;

    metrics.timestamp =
        std::chrono::steady_clock::time_point(
            std::chrono::duration_cast<
                std::chrono::steady_clock::duration
            >(
                std::chrono::duration<double>(
                    timestampSeconds
                )
            )
        );

    return metrics;
}

void testNormalCpuUsage()
{
    std::cout << "Running: testNormalCpuUsage\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 120, 30, 500, 1.0
    );

    const auto current = createMetrics(
        1000, 150, 50, 500, 3.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(result.has_value(), "Expected valid CPU result");

    check(
        std::abs(*result - 25.0) < 0.001,
        "Expected CPU usage of 25%"
    );

    std::cout << "PASSED: testNormalCpuUsage\n\n";
}

void testZeroCpuUsage()
{
    std::cout << "Running: testZeroCpuUsage\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 120, 30, 500, 1.0
    );

    const auto current = createMetrics(
        1000, 120, 30, 500, 2.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(result.has_value(), "Expected valid CPU result");

    check(
        std::abs(*result) < 0.001,
        "Expected zero CPU usage"
    );

    std::cout << "PASSED: testZeroCpuUsage\n\n";
}

void testMultithreadedCpuUsage()
{
    std::cout << "Running: testMultithreadedCpuUsage\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 100, 100, 500, 1.0
    );

    const auto current = createMetrics(
        1000, 300, 300, 500, 2.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(result.has_value(), "Expected valid CPU result");

    check(
        std::abs(*result - 400.0) < 0.001,
        "Expected CPU usage of 400%"
    );

    std::cout << "PASSED: testMultithreadedCpuUsage\n\n";
}

void testDifferentPid()
{
    std::cout << "Running: testDifferentPid\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 100, 100, 500, 1.0
    );

    const auto current = createMetrics(
        2000, 200, 200, 500, 2.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(
        !result.has_value(),
        "Expected nullopt for different PIDs"
    );

    std::cout << "PASSED: testDifferentPid\n\n";
}

void testDifferentProcessStartTime()
{
    std::cout << "Running: testDifferentProcessStartTime\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 100, 100, 500, 1.0
    );

    const auto current = createMetrics(
        1000, 200, 200, 600, 2.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(
        !result.has_value(),
        "Expected nullopt for different process instances"
    );

    std::cout << "PASSED: testDifferentProcessStartTime\n\n";
}

void testDecreasingCpuCounters()
{
    std::cout << "Running: testDecreasingCpuCounters\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 200, 100, 500, 1.0
    );

    const auto current = createMetrics(
        1000, 150, 120, 500, 2.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(
        !result.has_value(),
        "Expected nullopt for decreasing CPU counters"
    );

    std::cout << "PASSED: testDecreasingCpuCounters\n\n";
}

void testZeroElapsedTime()
{
    std::cout << "Running: testZeroElapsedTime\n";

    profiler::CpuUsageCalculator calculator(100);

    const auto previous = createMetrics(
        1000, 100, 100, 500, 1.0
    );

    const auto current = createMetrics(
        1000, 150, 150, 500, 1.0
    );

    const auto result =
        calculator.calculate(previous, current);

    check(
        !result.has_value(),
        "Expected nullopt for zero elapsed time"
    );

    std::cout << "PASSED: testZeroElapsedTime\n\n";
}

void testInvalidClockTicks()
{
    std::cout << "Running: testInvalidClockTicks\n";

    bool exceptionThrown = false;

    try
    {
        profiler::CpuUsageCalculator calculator(0);
    }
    catch (const std::invalid_argument&)
    {
        exceptionThrown = true;
    }

    check(
        exceptionThrown,
        "Expected exception for zero clock ticks"
    );

    std::cout << "PASSED: testInvalidClockTicks\n\n";
}

}

int main()
{
    try
    {
        testNormalCpuUsage();
        testZeroCpuUsage();
        testMultithreadedCpuUsage();
        testDifferentPid();
        testDifferentProcessStartTime();
        testDecreasingCpuCounters();
        testZeroElapsedTime();
        testInvalidClockTicks();

        std::cout << "All CpuUsageCalculator tests passed!\n";
    }
    catch (const std::exception& exception)
    {
        std::cerr << "TEST FAILURE: "
                  << exception.what() << '\n';

        return 1;
    }

    return 0;
}
