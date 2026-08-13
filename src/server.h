#ifndef SERVER_H
#define SERVER_H

#include "thread_pool.h"

class HttpServer {
public:
    HttpServer(int port, size_t pool_size);
    ~HttpServer();

    void start();

private:
    int server_fd;
    int port;
    ThreadPool pool;
};

#endif // SERVER_H
