#include "REPL.hpp"
#include "CommandParser.hpp"
#include <iostream>

REPL::REPL(BlinkStore& store) : db_(store) {}

void REPL::run() {
    while (true) {
        std::cout << "User> ";  // ✅ Match exact format in PDF
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) continue;
        if (input == "EXIT") break;  // ✅ Allow user to exit REPL
        process_command(input);
    }
}

void REPL::process_command(const std::string& cmd) {
    try {
        auto parsed = CommandParser::parse(cmd);

        if (parsed.action == "SET") {
            db_.set(parsed.key, parsed.value);
        } 
        else if (parsed.action == "GET") {
            std::string value = db_.get(parsed.key);
            if (value.empty()) {
                std::cout << "NULL" << std::endl;  // ✅ Match PDF
            } else {
                std::cout << value << std::endl;  // ✅ Just print value
            }
        } 
        else if (parsed.action == "DEL") {
            if (db_.del(parsed.key)) {
                std::cout << "Deleted." << std::endl;  // ✅ Match PDF
            } else {
                std::cout << "Does not exist." << std::endl;  // ✅ Match PDF
            }
        } 
    } 
    catch (const std::exception& e) {
        std::cout << "Invalid command." << std::endl;  // ✅ Catch incorrect input
    }
}


