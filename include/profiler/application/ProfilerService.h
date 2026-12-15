#pragma once

#include <chrono>
#include <cstddef>
#include <sys/types.h>

#include "profiler/process/ProcessMonitor.h"

namespace profiler{
    class ProfilerService{
        public:
            explicit ProfilerService(ProcessMonitor& monitor);

            void monitorProcess(
                pid_t pid,
                std::chrono::milliseconds samplingInterval,
                std::size_t sampleCount,
                const ProcessMonitor::SampleCallBack& callback
            );

        private:
            ProcessMonitor& monitor_;
    };
}