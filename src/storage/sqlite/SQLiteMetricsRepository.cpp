#include <chrono>
#include <cstdint>
#include <stdexcept>

#include "profiler/storage/sqlite/SQLiteMetricsRepository.h"
#include "profiler/storage/sqlite/SQLiteStatement.h"

namespace profiler{
    SQLiteMetricsRepository::SQLiteMetricsRepository(
        const std::string& databasePath) : connection_(databasePath){
        initializeSchema();
    }

    void SQLiteMetricsRepository::initializeSchema(){
        SQLiteStatement createTable(
            connection_,
                R"(
                    CREATE TABLE IF NOT EXISTS process_metrics
                    (
                        id INTEGER PRIMARY KEY AUTOINCREMENT,

                        pid INTEGER NOT NULL,
                        parent_pid INTEGER NOT NULL,
                        state TEXT NOT NULL,

                        user_cpu_ticks INTEGER NOT NULL,
                        system_cpu_ticks INTEGER NOT NULL,

                        minor_page_faults INTEGER NOT NULL,
                        major_page_faults INTEGER NOT NULL,

                        thread_count INTEGER NOT NULL,
                        start_time_ticks INTEGER NOT NULL,

                        virtual_memory_bytes INTEGER NOT NULL,
                        resident_pages INTEGER NOT NULL,

                        cpu_usage_percent REAL,

                        collected_at_ms INTEGER NOT NULL
                    );
                )"
        );

        createTable.step();

        SQLiteStatement createIndex(
            connection_,
             R"(
                CREATE INDEX IF NOT EXISTS idx_process_metrics_pid
                ON process_metrics(pid);
            )"
        );

        createIndex.step();
    }


    void SQLiteMetricsRepository::save(const ProcessSample& sample){
        SQLiteStatement statement(
            connection_,
            R"(
                INSERT INTO process_metrics
                (
                    pid,
                    parent_pid,
                    state,
                    user_cpu_ticks,
                    system_cpu_ticks,
                    minor_page_faults,
                    major_page_faults,
                    thread_count,
                    start_time_ticks,
                    virtual_memory_bytes,
                    resident_pages,
                    cpu_usage_percent,
                    collected_at_ms
                )
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);
            )");

        const ProcessMetrics& metrics = sample.metrics;

        statement.bindInt64(1, metrics.pid);
        statement.bindInt64(2, metrics.parentPid);

        const std::string state(1, metrics.state);
        statement.bindText(3, state);

        statement.bindInt64(4, metrics.userCpuTicks);
        statement.bindInt64(5, metrics.systemCpuTicks);
        statement.bindInt64(6, metrics.minorPageFaults);
        statement.bindInt64(7, metrics.majorPageFaults);
        statement.bindInt64(8, metrics.threadCount);
        statement.bindInt64(9, metrics.startTimeTicks);
        statement.bindInt64(10, metrics.virtualMemoryBytes);
        statement.bindInt64(11, metrics.residentPages);

        if (sample.cpuUsagePercent.has_value()){
            statement.bindDouble(12, *sample.cpuUsagePercent);
        }else{
            statement.bindNull(12);
        }

        const auto timestamp =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                sample.collectedAt.time_since_epoch()).count();

        statement.bindInt64(13, timestamp);

        statement.step();
    }

    std::vector<ProcessSample>
    SQLiteMetricsRepository::loadByPid(pid_t pid){
        SQLiteStatement statement(
            connection_,
            R"(
                SELECT
                    pid,
                    parent_pid,
                    state,
                    user_cpu_ticks,
                    system_cpu_ticks,
                    minor_page_faults,
                    major_page_faults,
                    thread_count,
                    start_time_ticks,
                    virtual_memory_bytes,
                    resident_pages,
                    cpu_usage_percent,
                    collected_at_ms
                FROM process_metrics
                WHERE pid = ?
                ORDER BY collected_at_ms ASC, id ASC;
            )");

        statement.bindInt64(1, pid);

        std::vector<ProcessSample> samples;

        while (statement.step() == SQLiteStatement::StepResult::Row){
            ProcessSample sample;

            sample.metrics.pid =
                static_cast<pid_t>(statement.columnInt64(0));

            sample.metrics.parentPid =
                static_cast<pid_t>(statement.columnInt64(1));

            const std::string state = statement.columnText(2);
            sample.metrics.state = state.empty() ? '\0' : state.front();

            sample.metrics.userCpuTicks =
                static_cast<std::uint64_t>(statement.columnInt64(3));

            sample.metrics.systemCpuTicks =
                static_cast<std::uint64_t>(statement.columnInt64(4));

            sample.metrics.minorPageFaults =
                static_cast<std::uint64_t>(statement.columnInt64(5));

            sample.metrics.majorPageFaults =
                static_cast<std::uint64_t>(statement.columnInt64(6));

            sample.metrics.threadCount =
                static_cast<std::uint64_t>(statement.columnInt64(7));

            sample.metrics.startTimeTicks =
                static_cast<std::uint64_t>(statement.columnInt64(8));

            sample.metrics.virtualMemoryBytes =
                static_cast<std::uint64_t>(statement.columnInt64(9));

            sample.metrics.residentPages =
                statement.columnInt64(10);

            if (!statement.columnIsNull(11)){
                sample.cpuUsagePercent =
                    statement.columnDouble(11);
            }

            const auto timestampMilliseconds =
                statement.columnInt64(12);

            sample.collectedAt =
                std::chrono::system_clock::time_point{
                    std::chrono::milliseconds{timestampMilliseconds}
                };

            samples.push_back(std::move(sample));
        }

        return samples;
    }
}