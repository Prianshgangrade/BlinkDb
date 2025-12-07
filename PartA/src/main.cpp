/**
 * @file main.cpp
 * @brief Entry point
 */
#include "StorageEngine/BlinkStore.hpp"
#include "REPL/REPL.hpp"

int main() {
    BlinkStore db;
    REPL repl(db);
    repl.run();
    return 0;
}