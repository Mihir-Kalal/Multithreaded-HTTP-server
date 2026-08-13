#include "http_parser.h"
#include <unistd.h>
#include <string>
#include <iostream>

void handle_connection(int client_fd) {
    char buffer[4096];
    std::string request;
    
    // Read until we find \r\n\r\n
    while (true) {
        ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
        if (bytes_read <= 0) {
            break; // connection closed or error
        }
        request.append(buffer, bytes_read);
        
        if (request.find("\r\n\r\n") != std::string::npos) {
            break;
        }
    }

    if (!request.empty()) {
        // Simulate some computational or I/O work (e.g., DB query)
        usleep(1000); // 1ms delay
        
        // Minimal parsing of request line (method + path)
        size_t first_space = request.find(' ');
        if (first_space != std::string::npos) {
            size_t second_space = request.find(' ', first_space + 1);
            if (second_space != std::string::npos) {
                // std::string method = request.substr(0, first_space);
                // std::string path = request.substr(first_space + 1, second_space - first_space - 1);
                // We parse it as per instructions but ignore to save time on logging.
            }
        }
    }

    // Always respond with a static response
    std::string body = "Hello from Multi-Threaded C++ Server!";
    std::string response = "HTTP/1.1 200 OK\r\n";
    response += "Content-Type: text/plain\r\n";
    response += "Content-Length: " + std::to_string(body.length()) + "\r\n";
    response += "Connection: close\r\n\r\n";
    response += body;

    // Write response
    write(client_fd, response.c_str(), response.length());

    // Close connection
    close(client_fd);
}
