
#include "profiler/process/ProcessMonitor.h"

#include "profiler/process/ProcfsReader.h"
#include "profiler/process/CpuUsageCalculator.h"
#include "profiler/storage/MetricsRepository.h"

#include <stdexcept>
#include <thread>
#include <optional>
#include <utility>
#include <unistd.h>

namespace profiler
{

// Obtain the Linux CPU accounting clock frequency.
namespace
{

std::uint64_t getClockTicksPerSecond()
{
    const long ticksPerSecond = ::sysconf(_SC_CLK_TCK);

    if (ticksPerSecond <= 0)
    {
        throw std::runtime_error(
            "Failed to obtain clock ticks per second"
        );
    }

    return static_cast<std::uint64_t>(ticksPerSecond);
}

}

// Hidden implementation of ProcessMonitor.
struct ProcessMonitor::Impl
{
    const ProcfsReader& reader;

    CpuUsageCalculator cpuUsageCalculator;

    MetricsRepository* repository = nullptr;

    Impl(
        const ProcfsReader& reader,
        std::uint64_t clockTicksPerSecond,
        MetricsRepository* repository
    )
        : reader(reader),
          cpuUsageCalculator(clockTicksPerSecond),
          repository(repository)
    {
    }
};

// Constructor using the system's clock tick frequency.
ProcessMonitor::ProcessMonitor(const ProcfsReader& reader, MetricsRepository* repository)
    : ProcessMonitor(reader, getClockTicksPerSecond(), repository)
{
}

// Constructor allowing an explicit clock tick frequency.
ProcessMonitor::ProcessMonitor(
    const ProcfsReader& reader,
    std::uint64_t clockTicksPerSecond,
    MetricsRepository* repository
)
    : impl_(
        std::make_unique<Impl>(
            reader,
            clockTicksPerSecond,
            repository
        )
    )
{
}

// Destructor must be defined where Impl is complete.
ProcessMonitor::~ProcessMonitor() = default;

// Move operations transfer ownership of the implementation.
ProcessMonitor::ProcessMonitor(ProcessMonitor&&) noexcept = default;

ProcessMonitor& ProcessMonitor::operator=(
    ProcessMonitor&&
) noexcept = default;

void ProcessMonitor::monitor(
    pid_t pid,
    std::chrono::milliseconds samplingInterval,
    std::size_t sampleCount,
    const SampleCallBack& callback
) const
{
    if (!impl_)
    {
        throw std::logic_error(
            "Cannot use a moved-from ProcessMonitor"
        );
    }

    if (samplingInterval.count() <= 0)
    {
        throw std::invalid_argument(
            "Sampling interval must be greater than zero"
        );
    }

    if (sampleCount == 0)
    {
        throw std::invalid_argument(
            "Sample count must be greater than zero"
        );
    }

    if (!callback)
    {
        throw std::invalid_argument(
            "Sample callback cannot be empty"
        );
    }

    // Holds the previous raw metrics for CPU calculation.
    std::optional<ProcessMetrics> previousMetrics;

    for (std::size_t i = 0; i < sampleCount; ++i)
    {
        // 1. Read current process metrics.
        ProcessMetrics currentMetrics =
            impl_->reader.readProcessMetrics(pid);

        // 2. Record collection timestamp.
        currentMetrics.timestamp =
            std::chrono::steady_clock::now();

        // 3. Create the output sample.
        ProcessSample sample;

        sample.metrics = currentMetrics;
        sample.collectedAt = std::chrono::system_clock::now();

        // 4. Calculate CPU usage if a previous sample exists.
        if (previousMetrics.has_value())
        {
            sample.cpuUsagePercent =
                impl_->cpuUsageCalculator.calculate(
                    *previousMetrics,
                    currentMetrics
                );
        }

        if (impl_->repository != nullptr){
            impl_->repository->save(sample);
        }

        // 5. Deliver the complete sample to the caller.
        callback(sample);

        // 6. Preserve the current metrics for the next iteration.
        previousMetrics = currentMetrics;

        // 7. Wait before collecting the next sample.
        if (i + 1 < sampleCount)
        {
            const auto nextSampleTime =
                std::chrono::steady_clock::now() + samplingInterval;

            std::this_thread::sleep_until(nextSampleTime);
        }
    }
}

}
