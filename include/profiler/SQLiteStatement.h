#pragma once

#include <memory>
#include <string>

namespace profiler{
    class SQLiteConnection;

    class SQLiteStatement{
        public:
            enum class StepResult{
                Row,
                Done
            };

            SQLiteStatement(
                SQLiteConnection& connection,
                const std::string& sql
            );

            ~SQLiteStatement();

            SQLiteStatement(const SQLiteStatement&) = delete;
            SQLiteStatement& operator=(const SQLiteStatement&) = delete;

            SQLiteStatement(SQLiteStatement&&) noexcept;
            SQLiteStatement& operator=(SQLiteStatement&&) noexcept;

            StepResult step();

        private:
            struct Impl;

            std::unique_ptr<Impl> impl_;
    };
}