
#include <iostream>
#include <stdexcept>
#include <utility>

#include "profiler/SQLiteConnection.h"

namespace
{

void check(bool condition, const char* message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

void testOpenInMemoryDatabase()
{
    std::cout << "Running: testOpenInMemoryDatabase\n";

    profiler::SQLiteConnection connection(":memory:");

    check(
        connection.isOpen(),
        "Expected SQLite connection to be open"
    );

    std::cout << "PASSED: testOpenInMemoryDatabase\n\n";
}

void testMoveConnection()
{
    std::cout << "Running: testMoveConnection\n";

    profiler::SQLiteConnection connection1(":memory:");

    check(
        connection1.isOpen(),
        "Connection1 should be open"
    );

    profiler::SQLiteConnection connection2(
        std::move(connection1)
    );

    check(
        connection2.isOpen(),
        "Connection2 should own the database connection"
    );

    check(
        !connection1.isOpen(),
        "Moved-from connection1 should be empty"
    );

    std::cout << "PASSED: testMoveConnection\n\n";
}

}

int main()
{
    try
    {
        testOpenInMemoryDatabase();
        testMoveConnection();

        std::cout << "All SQLiteConnection tests passed!\n";
        return 0;
    }
    catch (const std::exception& exception)
    {
        std::cerr << "TEST FAILURE: "
                  << exception.what() << '\n';

        return 1;
    }
}
