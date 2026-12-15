#pragma once

#include <sys/types.h>
#include <vector>

#include "profiler/core/ProcessSample.h"

//These interfaces are used to support less dependency on the SQLite database functions
//and to enable better portability and less modification on the code if the db changes.
namespace profiler{
    class MetricsRepository{
        public:
            virtual ~MetricsRepository() = default;
            virtual void save(const ProcessSample& sample) = 0;
            virtual std::vector<ProcessSample> loadByPid(pid_t pid) = 0;
    };
}