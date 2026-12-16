#pragma once

#include <chrono>
#include <cstddef>
#include <string>

namespace profiler{
    struct ProfilerConfig{
        std::chrono::milliseconds samplingInterval{1000};
        std::size_t sampleCount = 10;
        std::string databasePath = "metrics.db";
    };
}