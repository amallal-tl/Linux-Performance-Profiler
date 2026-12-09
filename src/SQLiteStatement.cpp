#include "profiler/SQLiteConnection.h"
#include "profiler/SQLiteStatement.h"

#include <sqlite3.h>
#include <stdexcept>
#include <utility>

namespace profiler{
    struct SQLiteStatement::Impl{
        sqlite3_stmt* statement = nullptr;

        Impl(sqlite3* database, const std::string& sql){
            if(database == nullptr){
                throw std::invalid_argument(
                    "Cannot prepare statement: database is not open"
                );
            }

            const int result = sqlite3_prepare_v2(
                database,
                sql.c_str(),
                -1,
                &statement,
                nullptr
            );

            if(result != SQLITE_OK){
                const std::string errorMessage = sqlite3_errmsg(database);

                if(statement != nullptr){
                    sqlite3_finalize(statement);
                    statement = nullptr;
                }

                if(statement == nullptr){
                    throw std::runtime_error(
                        "Failed to prepare SQLite statement: " + errorMessage
                    );
                }
            }
        }

        ~Impl(){
            if(statement != nullptr){
                sqlite3_finalize(statement);
                statement = nullptr;
            }
        }
    };

    SQLiteStatement::SQLiteStatement(SQLiteConnection& connection, const std::string& sql)
                                                        : impl_(std::make_unique<Impl>(connection.nativeHandle(), sql)){}

    SQLiteStatement::~SQLiteStatement() = default;

    SQLiteStatement::SQLiteStatement(SQLiteStatement&&) noexcept = default;

    SQLiteStatement& SQLiteStatement::operator=(SQLiteStatement&&) noexcept = default;

    SQLiteStatement::StepResult SQLiteStatement::step(){
        if(!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot execute an empty SQLite Statement"
            );
        }

        const int result = sqlite3_step(impl_->statement);

        //SQLITE_ROW: a result row is available.
        if(result == SQLITE_ROW){
            return StepResult::Row;
        }

        //SQLITE_DONE: execution has finished and there are no more rows.
        if(result == SQLITE_DONE){
            return StepResult::Done;
        }

        const std::string errorMessage = sqlite3_errmsg(
                                            sqlite3_db_handle(impl_->statement)
                                        );

        throw std::runtime_error(
            "Failed to execute SQLite statement: " + errorMessage
        );
    }
}