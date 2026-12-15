// collect multiple snapshots of an already-running process at a configurable interval

#pragma once

#include <chrono>
#include <cstddef>
#include <functional>
#include <cstdint>
#include <memory>
#include <sys/types.h>

#include "profiler/core/ProcessSample.h"
#include "profiler/process/ProcessMonitor.h"
#include "profiler/process/ProcfsReader.h"

namespace profiler{
    
    class ProcfsReader;
    class MetricsRepository;

    class ProcessMonitor{
        public:
            using SampleCallBack = std::function<void(const ProcessSample&)>;

            explicit ProcessMonitor(const ProcfsReader& reader, MetricsRepository* repository = nullptr);

            ProcessMonitor(
                const ProcfsReader& reader,
                std::uint64_t clockTicksPerSecond,
                MetricsRepository* repository = nullptr
            );

            ~ProcessMonitor();

            ProcessMonitor(const ProcessMonitor&) = delete;

            ProcessMonitor& operator=(const ProcessMonitor&) = delete;

            ProcessMonitor(ProcessMonitor&&) noexcept;

            ProcessMonitor& operator=(ProcessMonitor&&) noexcept;

            void monitor(
                pid_t pid,
                std::chrono::milliseconds samplingInterval,
                std::size_t sampleCount,
                const SampleCallBack& callback
            ) const;

        private:
            struct Impl;
            std::unique_ptr<Impl> impl_;
    };
}