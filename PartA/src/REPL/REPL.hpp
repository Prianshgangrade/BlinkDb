#pragma once
#include "src/StorageEngine/BlinkStore.hpp"

/**
 * @class REPL
 * @brief Provides an interactive command-line interface for BlinkStore.
 */
class REPL {
public:
    /**
     * @brief Constructs the REPL with a reference to a BlinkStore instance.
     * @param store Reference to BlinkStore.
     */
    REPL(BlinkStore& store);

    /**
     * @brief Starts the REPL loop.
     */
    void run();

private:
    BlinkStore& db_;  ///< Reference to the key-value store.

    /**
     * @brief Processes user input commands.
     * @param cmd The command string entered by the user.
     */
    void process_command(const std::string& cmd);
};
