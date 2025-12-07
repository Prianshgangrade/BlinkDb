#pragma once
#include <string>
#include <regex>
#include <stdexcept>

/**
 * @class CommandParser
 * @brief Parses user input commands into structured data.
 */
class CommandParser {
public:
    /**
     * @struct ParsedCommand
     * @brief Stores parsed command components.
     */
    struct ParsedCommand {
        std::string action;  ///< Command type: SET, GET, DEL
        std::string key;     ///< Key in the key-value store
        std::string value;   ///< Optional value for SET command
    };

    /**
     * @brief Parses a command string into a structured format.
     * @param input The raw command string.
     * @return ParsedCommand structure containing command details.
     * @throws std::runtime_error If the command format is invalid.
     */
    static ParsedCommand parse(const std::string& input) {
        try {
            const std::regex cmd_re(
                "^(SET|GET|DEL)\\s+(\\w+)(?:\\s+(?:\"([^\"]*)\"|(\\S+)))?$"
            );

            std::smatch matches;
            if (std::regex_match(input, matches, cmd_re)) {
                ParsedCommand cmd;
                cmd.action = matches[1];
                cmd.key = matches[2];

                if (matches[3].matched) {
                    cmd.value = matches[3];
                } else if (matches[4].matched) {
                    cmd.value = matches[4];
                }

                return cmd;
            }
        } catch (const std::exception& e) {
            throw std::runtime_error("Regex parsing error: " + std::string(e.what()));
        }

        throw std::runtime_error("Invalid command format");
    }
};
