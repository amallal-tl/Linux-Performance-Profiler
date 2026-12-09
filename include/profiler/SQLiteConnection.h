#pragma once

#include <memory>
#include <string>

struct sqlite3;

namespace profiler{
    class SQLiteStatement;
    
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

            friend class SQLiteStatement;
            sqlite3* nativeHandle() const noexcept;
    };
}