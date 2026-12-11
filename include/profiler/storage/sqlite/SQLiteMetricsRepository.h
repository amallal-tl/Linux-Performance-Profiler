#pragma once

#include <string>

#include "profiler/storage/MetricsRepository.h"
#include "profiler/storage/sqlite/SQLiteConnection.h"

namespace profiler{
    class SQLiteMetricsRepository final : public MetricsRepository{
        public:
            explicit SQLiteMetricsRepository(const std::string& databasePath);
            void save(const ProcessSample& sample) override;
            std::vector<ProcessSample> loadByPid(pid_t pid) override;

        private:
            SQLiteConnection connection_;
            void initializeScheme();
    };
}