//Owns the database connection (sqlite3*)

#include <sqlite3.h>

#include <stdexcept>
#include <utility>

#include "profiler/storage/sqlite/SQLiteConnection.h"

namespace profiler{
    struct SQLiteConnection::Impl{
        sqlite3* database = nullptr;

        explicit Impl(const std::string& databasePath){
            const int result = sqlite3_open_v2(
                databasePath.c_str(),
                &database,
                SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
                nullptr
            );

            if(result != SQLITE_OK){
                const std::string errorMessage = 
                    database != nullptr ? 
                    sqlite3_errmsg(database) :
                    sqlite3_errstr(result);

                if(database != nullptr){
                    sqlite3_close_v2(database);
                    database = nullptr;
                }

                throw std::runtime_error(
                    "Falied to open SQLite database : " + errorMessage
                );
            }
        }

        ~Impl(){
            if(database != nullptr){
                sqlite3_close_v2(database);
                database = nullptr;
            }
        }
    };

    SQLiteConnection::SQLiteConnection(const std::string& databasePath)
        : impl_(std::make_unique<Impl>(databasePath)){}
    
    SQLiteConnection::~SQLiteConnection() = default;

    SQLiteConnection::SQLiteConnection(SQLiteConnection&&) noexcept = default;

    SQLiteConnection& SQLiteConnection::operator=(SQLiteConnection&&) noexcept = default;

    bool SQLiteConnection::isOpen() const noexcept{
        return impl_ != nullptr && impl_->database != nullptr;
    }

    sqlite3* SQLiteConnection::nativeHandle() const noexcept{
        return impl_ != nullptr ? impl_->database : nullptr; 
    }
}