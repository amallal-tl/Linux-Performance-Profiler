#include <sqlite3.h>

#include <stdexcept>
#include <utility>

#include "profiler/SQLiteConnection.h"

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
}