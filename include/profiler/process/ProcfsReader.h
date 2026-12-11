#pragma once

#include "profiler/core/ProcessMetrics.h"

namespace profiler{
    class ProcfsReader{
        public:
            ProcessMetrics readProcessMetrics(pid_t pid) const;
    };
}