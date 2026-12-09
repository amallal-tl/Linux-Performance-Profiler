#include "profiler/SQLiteConnection.h"
#include "profiler/SQLiteStatement.h"

#include <sqlite3.h>
#include <stdexcept>
#include <utility>
#include <limits>
#include <cstdint>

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

        void checkBindResult(int result){
            if(result != SQLITE_OK){
                const std::string errorMessage = sqlite3_errmsg(sqlite3_db_handle(statement));   
                throw std::runtime_error("Failed to bind SQLite Statement: " + errorMessage);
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

    void SQLiteStatement::bindInt64(int index, std::int64_t value){
        if (!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot bind parameter to an empty SQLite statement"
            );
        }

        const int result = sqlite3_bind_int64(
            impl_->statement,
            index,
            static_cast<sqlite3_int64>(value)
        );

        impl_->checkBindResult(result);
    }

    void SQLiteStatement::bindDouble(int index, double value){
        if (!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot bind parameter to an empty SQLite statement"
            );
        }

        const int result = sqlite3_bind_double(
            impl_->statement,
            index,
            value
        );

        impl_->checkBindResult(result);
    }

    void SQLiteStatement::bindText(int index, const std::string& value){
        if (!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot bind parameter to an empty SQLite statement"
            );
        }

        if (value.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())){
            throw std::length_error(
                "SQLite text parameter is too large"
            );
        }

        const int result = sqlite3_bind_text(
            impl_->statement,
            index,
            value.data(),
            static_cast<int>(value.size()),
            SQLITE_TRANSIENT
        );

        impl_->checkBindResult(result);
    }

    std::int64_t SQLiteStatement::columnInt64(int index) const {
        if (!impl_ || impl_->statement == nullptr) {
            throw std::logic_error(
                "Cannot read from an empty SQLite statement"
            );
        }

        return static_cast<std::int64_t>(
            sqlite3_column_int64(impl_->statement, index)
        );
    }

    double SQLiteStatement::columnDouble(int index) const {
        if (!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot read from an empty SQLite statement"
            );
        }

        return sqlite3_column_double(impl_->statement, index);
    }

    std::string SQLiteStatement::columnText(int index) const{
        if (!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot read from an empty SQLite statement"
            );
        }

        const unsigned char* text =
            sqlite3_column_text(impl_->statement, index);

        if (text == nullptr){
            return {};
        }

        return reinterpret_cast<const char*>(text);
    }

    bool SQLiteStatement::columnIsNull(int index) const {
        if (!impl_ || impl_->statement == nullptr){
            throw std::logic_error(
                "Cannot inspect an empty SQLite statement"
            );
        }

        return sqlite3_column_type(impl_->statement, index)
            == SQLITE_NULL;
    }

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