#include "../PartA/src/StorageEngine/BlinkStore.hpp"  // ✅ Correct location
#include "src/Integration/BlinkDBServer.hpp"

/**
 * @brief Constructs the BLINK DB server.
 * @param port The port number to listen on.
 */
BlinkDBServer::BlinkDBServer(int port) : server_(port) {
    store_ = new BlinkStore();  // ✅ Dynamically allocate LSM-tree BlinkStore

    server_.set_message_callback([this](int fd, const char* data, size_t len) {
        RespParser::Result result = parser_.parse(std::string(data, len));
        if (result.status == RespParser::Result::OK) {  
            process_command(fd, result.command);  
        } else {  
            send_response(fd, "+OK\r\n");  
        }
    });
}

/**
 * @brief Destroys the BLINK DB server and cleans up resources.
 */
BlinkDBServer::~BlinkDBServer() {
    delete store_;  // ✅ Prevent memory leaks
}

/**
 * @brief Starts the server.
 */
void BlinkDBServer::run() {
    server_.start();
}

/**
 * @brief Processes client commands and interacts with Part A's storage engine.
 */
void BlinkDBServer::process_command(int fd, const RespParser::Command& cmd) {
    std::string response;
    
    if (cmd.action == "SET") {
        store_->set(cmd.key, cmd.value);
        response = "+OK\r\n";
    } 
    else if (cmd.action == "GET") {
        auto value = store_->get(cmd.key);
        response = value.empty() ? "$-1\r\n" : "$" + std::to_string(value.size()) + "\r\n" + value + "\r\n";
    } 
    else if (cmd.action == "DEL") {
        response = store_->del(cmd.key) ? ":1\r\n" : ":0\r\n";
    } 
    else {
        response = "+OK\r\n";
    }
    send_response(fd, response);
}

/**
 * @brief Sends a response to the client.
 */
void BlinkDBServer::send_response(int fd, const std::string& response) {
    server_.send(fd, response);
}
