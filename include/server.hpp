#ifndef SERVER_HPP
#define SERVER_HPP

#include <arpa/inet.h>
#include "threadpool.hpp"

class Server{
    private:
        int server_fd;
        unsigned short port;
        ThreadPool thread_pool;

        static void handle_client(int cfd, sockaddr_in caddr);

    public:
        explicit Server(unsigned short port = 9999);

        ~Server();

        Server(const Server&) = delete;
        Server& operator=(const Server&) = delete;

        bool start();

};

#endif
