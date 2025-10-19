#include "server.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>

static void set_nonblocking(int fd){
    int flags = fcntl(fd, F_GETFL, 0);
    if(flags == -1){
        perror("fcntl F_GETFL failed");
        return;
    }
    if(fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1){
        perror("fcntl F_SETFL failed");
    }
}

Server::Server(unsigned short port) : server_fd(-1), port(port), epoll() {}

Server::~Server(){
    if(server_fd != -1){
        close(server_fd);
        std::cout << "Server closed" << std::endl;
    }
}

void Server::handle_client(int cfd, sockaddr_in caddr){
    char ip[32];
    inet_ntop(AF_INET, &caddr.sin_addr.s_addr, ip, sizeof(ip));
    int port = ntohs(caddr.sin_port);
    printf("[+] New client connected: %s:%d\n", ip, port);

    char buff[1024];
    while(true){
        memset(buff, 0, sizeof(buff));
        int len = recv(cfd, buff, sizeof(buff) - 1, 0);
        if(len > 0){
            buff[len] = '\0';
            printf("[%s:%d] say: %s", ip, port, buff);
            send(cfd, buff, len, 0);
        }else if(len == 0){
            printf("[-] Client %s:%d disconnected.\n", ip, port);
            break;
        }else{
            if(errno == EAGAIN || errno == EWOULDBLOCK){
                continue;
            }
            perror("recv error");
            break;
        }
    }

    close(cfd);
}

bool Server::start(){
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1){
        perror("socket creation error!");
        return false;
    }

    int opt = 1;
    if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1){
        perror("setsockopt error");
        close(server_fd);
        server_fd = -1;
        return false;
    }

    struct sockaddr_in saddr{};
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = INADDR_ANY;

    if(bind(server_fd, (struct sockaddr*)&saddr, sizeof(saddr)) == -1){
        perror("bind error");
        close(server_fd);
        server_fd = -1;
        return false;
    }
    
    if(listen(server_fd, 128) == -1){
        perror("listen error");
        close(server_fd);
        server_fd = -1;
        return false;
    }

    set_nonblocking(server_fd);

    if(epoll.add_fd(server_fd, EPOLLIN) == -1){
        perror("epoll add listen fd error");
        close(server_fd);
        server_fd = -1;
        return false;
    }

    printf("Server listening on port %d (thread pool mode)...\n", port);

    while(true){
        int num_events = epoll.wait(-1);
        if(num_events == -1){
            perror("epoll wait error");
            continue;
        }

        for(int i = 0; i < num_events; ++i){
            int fd = epoll.get_events()[i].data.fd;
            uint32_t events = epoll.get_events()[i].events;

            if (fd == server_fd && (events & EPOLLIN)) {
                struct sockaddr_in caddr {};
                socklen_t addrlen = sizeof(caddr);
                int cfd = accept(server_fd, (struct sockaddr*)&caddr, &addrlen);
                if (cfd == -1) {
                    if (errno != EAGAIN && errno != EWOULDBLOCK) {
                        perror("accept error");
                    }
                    continue;
                }
                thread_pool.enqueue(handle_client, cfd, caddr);
            }
        }

    }

    return true;
}

