#pragma once
#include <functional>
#include <string>
#include <sys/epoll.h>

/**
 * @brief A TCP server that handles incoming client connections using epoll for event-driven programming.
 */
class TcpServer {
public:
    /**
     * @brief Constructs a TcpServer to listen on the specified port.
     * 
     * @param port The port on which the server listens for incoming connections.
     */
    explicit TcpServer(int port);

    /**
     * @brief Destructor to close open file descriptors when the TcpServer is destroyed.
     */
    ~TcpServer();

    /**
     * @brief Starts the server and enters the event loop to handle incoming connections.
     * 
     * The method continuously waits for events such as new connections or data from clients,
     * and processes them accordingly.
     */
    void start();

    /**
     * @brief Sends data to a client.
     * 
     * @param fd The socket file descriptor of the client.
     * @param data The data to send to the client.
     */
    void send(int fd, const std::string& data);

    /**
     * @brief Sets the callback function that will be invoked when a message is received.
     * 
     * @param cb A callback function that takes the client's socket file descriptor,
     *           the message data, and the message size.
     */
    void set_message_callback(std::function<void(int, const char*, size_t)> cb);

private:
    int port_;                    ///< The port number on which the server listens for connections.
    int epoll_fd_;                ///< File descriptor for the epoll instance.
    int listen_fd_;               ///< File descriptor for the server's listening socket.
    std::function<void(int, const char*, size_t)> callback_;  ///< The callback function for message handling.

    /**
     * @brief Sets up the listener socket and prepares it for accepting connections.
     * 
     * This function binds the server socket to the specified port and sets it to listen
     * for incoming connections, adding it to the epoll instance.
     * 
     * @throws std::runtime_error if socket creation, binding, or listening fails.
     */
    void setup_listener();

    /**
     * @brief Handles events triggered by epoll, including new connections and incoming messages.
     * 
     * @param num_events The number of events ready for processing.
     */
    void handle_events(int num_events);

    /**
     * @brief Accepts an incoming client connection and adds it to the epoll instance.
     */
    void accept_connection();

    /**
     * @brief Closes a client connection.
     * 
     * @param fd The socket file descriptor of the client to close.
     */
    void close_connection(int fd);
};
