// collect multiple snapshots of an already-running process at a configurable interval

#pragma once

#include <chrono>
#include <cstddef>
#include <functional>
#include <cstdint>
#include <memory>
#include <sys/types.h>

#include "profiler/ProcessSample.h"
#include "profiler/ProcessMonitor.h"
#include "profiler/ProcfsReader.h"

namespace profiler{
    
    class ProcfsReader;

    class ProcessMonitor{
        public:
            using SampleCallBack = std::function<void(const ProcessSample&)>;

            explicit ProcessMonitor(const ProcfsReader& reader);

            ProcessMonitor(
                const ProcfsReader& reader,
                std::uint64_t clockTicksPerSecond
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