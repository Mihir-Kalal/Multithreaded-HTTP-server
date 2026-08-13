#include "server.h"
#include "http_parser.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdexcept>
#include <cstring>

HttpServer::HttpServer(int port, size_t pool_size) : port(port), pool(pool_size) {
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        throw std::runtime_error("Failed to create socket");
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("setsockopt failed");
    }

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        throw std::runtime_error("bind failed");
    }

    if (listen(server_fd, 512) < 0) {
        throw std::runtime_error("listen failed");
    }
}

HttpServer::~HttpServer() {
    close(server_fd);
}

void HttpServer::start() {
    std::cout << "Server listening on port " << port << "...\n";
    
    while (true) {
        struct sockaddr_in client_address;
        socklen_t client_addr_len = sizeof(client_address);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_address, &client_addr_len);
        
        if (client_fd < 0) {
            std::cerr << "accept failed\n";
            continue;
        }

        pool.enqueue(handle_connection, client_fd);
    }
}
