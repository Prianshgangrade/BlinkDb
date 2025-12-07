#pragma once
#include <string>
#include <string_view>
#include <vector>

/**
 * @class RespParser
 * @brief Parses RESP-2 (Redis Serialization Protocol) formatted input strings.
 *
 * This class provides a method to parse RESP commands such as `SET`, `GET`, and `DEL`,
 * extracting the command action, key, and value where applicable.
 */
class RespParser {
public:
    /**
     * @struct Command
     * @brief Represents a parsed RESP command.
     *
     * Stores the extracted command action (e.g., `SET`, `GET`, `DEL`), 
     * key, and optional value.
     */
    struct Command {
        std::string action;  ///< The command type (SET, GET, DEL).
        std::string key;     ///< The key associated with the command.
        std::string value;   ///< The value (only for SET command).
    };

    /**
     * @struct Result
     * @brief Holds the result of a RESP parsing operation.
     *
     * Contains the parsing status (`OK` or `ERROR`) and a `Command` object 
     * with extracted values.
     */
    struct Result {
        /**
         * @enum Status
         * @brief Represents parsing status.
         *
         * `OK` indicates successful parsing, while `ERROR` indicates failure.
         */
        enum Status { OK, ERROR };

        Status status;   ///< Parsing status.
        Command command; ///< Parsed command details.
    };

    /**
     * @brief Parses a RESP-2 formatted command from input.
     *
     * This method processes a Redis-like command string and extracts the command,
     * key, and optional value.
     *
     * @param input The RESP-2 formatted command string.
     * @return Result Struct containing the parsed command and status.
     */
    Result parse(std::string_view input);
};
