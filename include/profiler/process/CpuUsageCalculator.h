#pragma once

#include <cstdint>
#include <optional>

#include "profiler/core/ProcessMetrics.h"

namespace profiler{
    class CpuUsageCalculator{
        public:
            explicit CpuUsageCalculator(
                std::uint64_t clockTicksPerSecond
            );

            std::optional<double> calculate(
                const ProcessMetrics& previous,
                const ProcessMetrics& current
            ) const;

        private:
            std::uint64_t clockTicksPerSecond_;
    };
}