#pragma once

#include <optional>

#include "profiler/core/ProcessMetrics.h"

namespace profiler{
    struct ProcessSample{
        ProcessMetrics metrics;
        std::optional<double> cpuUsagePercent;
         // Actual calendar time when this sample was collected.
        std::chrono::system_clock::time_point collectedAt;
    };
}