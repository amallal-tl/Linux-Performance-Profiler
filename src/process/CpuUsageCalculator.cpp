
#include "profiler/process/CpuUsageCalculator.h"

#include <stdexcept>

namespace profiler
{

CpuUsageCalculator::CpuUsageCalculator(
    std::uint64_t clockTicksPerSecond
)
    : clockTicksPerSecond_(clockTicksPerSecond)
{
    if (clockTicksPerSecond_ == 0)
    {
        throw std::invalid_argument(
            "Clock ticks per second must be greater than zero"
        );
    }
}

std::optional<double> CpuUsageCalculator::calculate(
    const ProcessMetrics& previous,
    const ProcessMetrics& current
) const
{
    // 1. Verify that both samples belong to the same process.
    if (previous.pid != current.pid)
    {
        return std::nullopt;
    }

    // 2. Verify that the process has not restarted.
    if (previous.startTimeTicks != current.startTimeTicks)
    {
        return std::nullopt;
    }

    // 3. CPU counters must not decrease.
    if (current.userCpuTicks < previous.userCpuTicks ||
        current.systemCpuTicks < previous.systemCpuTicks)
    {
        return std::nullopt;
    }

    // 4. Calculate the elapsed time.
    const std::chrono::duration<double> elapsed =
        current.timestamp - previous.timestamp;

    if (elapsed.count() <= 0.0)
    {
        return std::nullopt;
    }

    // 5. Calculate CPU tick differences.
    const std::uint64_t userTickDifference =
        current.userCpuTicks - previous.userCpuTicks;

    const std::uint64_t systemTickDifference =
        current.systemCpuTicks - previous.systemCpuTicks;

    const double userCpuTimeSeconds =
    static_cast<double>(userTickDifference) /
    static_cast<double>(clockTicksPerSecond_);

    const double systemCpuTimeSeconds =
        static_cast<double>(systemTickDifference) /
        static_cast<double>(clockTicksPerSecond_);

    const double cpuTimeSeconds =
        userCpuTimeSeconds + systemCpuTimeSeconds;


    // 7. Calculate CPU utilisation percentage.
    const double cpuUsage =
        (cpuTimeSeconds / elapsed.count()) * 100.0;

    return cpuUsage;
}

}
