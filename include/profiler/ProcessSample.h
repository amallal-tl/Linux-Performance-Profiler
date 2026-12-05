#pragma once

#include <optional>

#include "profiler/ProcessMetrics.h"

namespace profiler{
    struct ProcessSample{
        ProcessMetrics metrics;
        std::optional<double> cpuUsagePercent;
    };
}