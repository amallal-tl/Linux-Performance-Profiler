#pragma once

#include <memory>
#include <string>
#include <cstdint>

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

            void bindInt64(int index, std::int64_t value);
            void bindDouble(int index, double value);
            void bindText(int index, const std::string& value);

            std::int64_t columnInt64(int index) const;

            double columnDouble(int index) const;

            std::string columnText(int index) const;

            bool columnIsNull(int index) const;

            StepResult step();

            void reset();

            void bindNull(int index);

        private:
            struct Impl;

            std::unique_ptr<Impl> impl_;
    };
}