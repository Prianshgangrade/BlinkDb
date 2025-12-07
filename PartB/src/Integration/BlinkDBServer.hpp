#pragma once
#include "src/Network/TcpServer.hpp"
#include "src/Network/RespParser.hpp"

// ✅ Forward declare BlinkStore instead of including full header
class BlinkStore;

/**
 * @class BlinkDBServer
 * @brief Handles client requests and processes database commands.
 */
class BlinkDBServer {
public:
    /**
     * @brief Constructs the BLINK DB server.
     * @param port The port number to listen on.
     */
    explicit BlinkDBServer(int port);

    /**
     * @brief Destroys the BLINK DB server.
     */
    ~BlinkDBServer();

    /**
     * @brief Starts the database server.
     */
    void run();

private:
    BlinkStore* store_;  // ✅ Pointer to LSM-tree-based BlinkStore (avoids unnecessary copies)
    TcpServer server_;
    RespParser parser_;

    /**
     * @brief Processes incoming client commands.
     * @param fd Client socket descriptor.
     * @param cmd Parsed command.
     */
    void process_command(int fd, const RespParser::Command& cmd);

    /**
     * @brief Sends a response to the client.
     * @param fd Client socket descriptor.
     * @param response The response string.
     */
    void send_response(int fd, const std::string& response);
};
