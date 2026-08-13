#include "server.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    int port = 8080;
    size_t pool_size = 8;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--port" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "--pool-size" && i + 1 < argc) {
            pool_size = std::stoull(argv[++i]);
        }
    }

    try {
        HttpServer server(port, pool_size);
        server.start();
    } catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
