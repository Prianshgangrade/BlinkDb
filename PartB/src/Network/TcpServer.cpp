#include "src/Network/TcpServer.hpp"
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <stdexcept>

/**
 * @brief Constructs a TCP server and initializes epoll.
 * 
 * @param port The port on which the server listens for connections.
 * @throws std::runtime_error If epoll instance creation fails.
 */
TcpServer::TcpServer(int port) : port_(port) {
    if ((epoll_fd_ = epoll_create1(0)) == -1)
        throw std::runtime_error("Failed to create epoll instance");

    setup_listener();
}

/**
 * @brief Destructor for TcpServer. Closes epoll and listener sockets.
 */
TcpServer::~TcpServer() {
    close(epoll_fd_);
    close(listen_fd_);
}

/**
 * @brief Sets up the server's listening socket and adds it to epoll.
 * 
 * @throws std::runtime_error If socket creation, binding, or listening fails.
 */
void TcpServer::setup_listener() {
    listen_fd_ = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    if (listen_fd_ == -1)
        throw std::runtime_error("Failed to create socket");

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd_, (struct sockaddr*)&addr, sizeof(addr)) == -1)
        throw std::runtime_error("Bind failed");

    if (listen(listen_fd_, 128) == -1)
        throw std::runtime_error("Listen failed");

    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = listen_fd_;
    if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, listen_fd_, &ev) == -1)
        throw std::runtime_error("Failed to add listener to epoll");
}

/**
 * @brief Starts the epoll event loop, handling incoming connections and messages.
 * 
 * @throws std::runtime_error If epoll_wait fails.
 */
void TcpServer::start() {
    epoll_event events[1024];
    while (true) {
        int num_ready = epoll_wait(epoll_fd_, events, 1024, -1);
        if (num_ready == -1)
            throw std::runtime_error("Epoll wait error");

        for (int i = 0; i < num_ready; ++i) {
            if (events[i].data.fd == listen_fd_) {
                accept_connection();
            } else {
                char buffer[4096];
                ssize_t count = read(events[i].data.fd, buffer, sizeof(buffer));
                if (count > 0) {
                    callback_(events[i].data.fd, buffer, count);
                } else {
                    close_connection(events[i].data.fd);
                }
            }
        }
    }
}

/**
 * @brief Sends data to a client through the specified file descriptor.
 * 
 * @param fd The client socket file descriptor.
 * @param data The string data to send.
 */
void TcpServer::send(int fd, const std::string& data) {
    ::send(fd, data.data(), data.size(), MSG_NOSIGNAL);
}

/**
 * @brief Accepts new client connections and adds them to epoll.
 */
void TcpServer::accept_connection() {
    while (true) {
        int conn_fd = accept4(listen_fd_, nullptr, nullptr, SOCK_NONBLOCK);
        if (conn_fd == -1)
            break;

        epoll_event ev{};
        ev.events = EPOLLIN;
        ev.data.fd = conn_fd;
        epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, conn_fd, &ev);
    }
}

/**
 * @brief Sets the callback function to be triggered on message reception.
 * 
 * @param cb A function that handles incoming messages.
 */
void TcpServer::set_message_callback(std::function<void(int, const char*, size_t)> cb) {
    callback_ = std::move(cb);
}

/**
 * @brief Closes the connection for a given client.
 * 
 * @param fd The client socket file descriptor.
 */
void TcpServer::close_connection(int fd) {
    epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, fd, nullptr);
    close(fd);
}
