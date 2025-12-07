#include "src/Network/RespParser.hpp"
#include <sstream>
#include <stdexcept>

/**
 * @brief Parses a RESP (REdis Serialization Protocol) command from input.
 * 
 * This function tokenizes the input string and validates it as a Redis-like 
 * command (SET, GET, DEL). It extracts the command, key, and value (if applicable).
 * 
 * @param input The input string to parse.
 * @return RespParser::Result Struct containing the parsed command and status.
 */
RespParser::Result RespParser::parse(std::string_view input) {
    RespParser::Result result;

    try {
        // ✅ Fix: Use curly braces `{}` to avoid function declaration ambiguity
        std::istringstream stream{std::string(input)};

        std::string token;
        std::vector<std::string> tokens;

        // ✅ Tokenize input by whitespace
        while (stream >> token) {
            tokens.push_back(token);
        }

        // ✅ Ensure valid command structure
        if (tokens.empty()) {
            result.status = RespParser::Result::ERROR;
            return result;
        }

        // ✅ Store the command action
        result.command.action = tokens[0];

        // ✅ Parse SET command (requires key and value)
        if (tokens[0] == "SET") {
            if (tokens.size() < 3) {
                result.status = RespParser::Result::ERROR;
                return result;
            }
            result.command.key = tokens[1];
            result.command.value = tokens[2];
        } 
        // ✅ Parse GET and DEL commands (require only key)
        else if (tokens[0] == "GET" || tokens[0] == "DEL") {
            if (tokens.size() < 2) {
                result.status = RespParser::Result::ERROR;
                return result;
            }
            result.command.key = tokens[1];
        } 
        // ✅ Handle unknown commands
        else {
            result.status = RespParser::Result::ERROR;
            return result;
        }

        result.status = RespParser::Result::OK;
    } 
    catch (const std::exception&) {
        result.status = RespParser::Result::ERROR;
    }

    return result;
}
