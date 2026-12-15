#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "profiler/application/ProfilerService.h"
#include "profiler/process/ProcfsReader.h"
#include "profiler/process/ProcessMonitor.h"
#include "profiler/storage/sqlite/SQLiteMetricsRepository.h"

int main(int argc, char* argv[])
{
    try
    {
        if (argc != 2)
        {
            std::cerr << "Usage: profiler <PID>\n";
            return 1;
        }

        const long parsedPid = std::stol(argv[1]);

        if (parsedPid <= 0)
        {
            throw std::invalid_argument("PID must be positive");
        }

        const pid_t pid = static_cast<pid_t>(parsedPid);

        profiler::SQLiteMetricsRepository repository("metrics.db");

        profiler::ProcfsReader reader;

        profiler::ProcessMonitor monitor(reader, &repository);

        profiler::ProfilerService service(monitor);

        std::cout << "Monitoring PID: " << pid << '\n';
        std::cout << "Database: metrics.db\n\n";

        service.monitorProcess(
            pid,
            std::chrono::milliseconds(1000),
            10,
            [](const profiler::ProcessSample& sample)
            {
                std::cout
                    << "PID: " << sample.metrics.pid
                    << " | Threads: " << sample.metrics.threadCount;

                if (sample.cpuUsagePercent.has_value())
                {
                    std::cout
                        << " | CPU: "
                        << *sample.cpuUsagePercent << "%";
                }
                else
                {
                    std::cout << " | CPU: N/A";
                }

                std::cout << '\n';
            });

        std::cout << "\nMonitoring completed successfully.\n";
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Profiler error: "
                  << exception.what() << '\n';

        return 1;
    }

    return 0;
}