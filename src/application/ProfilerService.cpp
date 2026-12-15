#include "profiler/application/ProfilerService.h"

namespace profiler{
    ProfilerService::ProfilerService(ProcessMonitor& monitor) : monitor_(monitor){

    }

    void ProfilerService::monitorProcess(
        pid_t pid,
        std::chrono::milliseconds samplingInterval,
        std::size_t sampleCount,
        const ProcessMonitor::SampleCallBack& callBack
    ){
        monitor_.monitor(
            pid,
            samplingInterval,
            sampleCount,
            callBack
        );
    }
}