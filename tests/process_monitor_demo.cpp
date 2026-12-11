#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "profiler/process/ProcessMonitor.h"
#include "profiler/process/ProcfsReader.h"
#include "profiler/core/ProcessSample.h"

int main(int argc, char* argv[]){
    try{
        if(argc != 2){
            std::cerr << "Usage: process_monitor_demo <PID>\n" << std::endl;
            return 1;
        }

        const pid_t pid = static_cast<pid_t> (std::stoi(argv[1]));

        if(pid <= 0){
            throw std::invalid_argument("PID must be greater than zero");
        }

        profiler::ProcfsReader reader;
        profiler::ProcessMonitor monitor(reader);

        std::cout << "Monitoring process" << pid << std::endl;

        monitor.monitor(
            pid,
            std::chrono::milliseconds(500),
            10,
            [](const profiler::ProcessSample& sample){
                std::cout << "PID : " << sample.metrics.pid
                          << " | State : " << sample.metrics.state
                          << " | CPU " ;
                        
                if (sample.cpuUsagePercent.has_value())
                {
                    std::cout
                        << std::fixed
                        << std::setprecision(2)
                        << *sample.cpuUsagePercent
                        << "%";
                }
                else
                {
                    std::cout << "Calculating...";
                }

                std::cout << std::endl;
            }
        );

        return 0;
    } catch (const std::exception& exception){
        std::cerr << "Monitoring failed: "
                  << exception.what() << std::endl;

        return 1;
    }
}