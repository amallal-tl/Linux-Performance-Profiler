#pragma once

#include <memory>
#include <string>

namespace profiler{
    class SQLiteConnection{
        public:
            explicit SQLiteConnection(const std::string& databasePath);

            ~SQLiteConnection();

            // A database connection should have unique ownership.
            SQLiteConnection(const SQLiteConnection& ) = delete;
            SQLiteConnection& operator=(const SQLiteConnection&) = delete;

            //The ownership can be transfered
            SQLiteConnection(SQLiteConnection&&) noexcept;
            SQLiteConnection& operator=(SQLiteConnection&&) noexcept;

            bool isOpen() const noexcept;
        
        private:
            struct Impl;
            std::unique_ptr<Impl> impl_;
    };
}