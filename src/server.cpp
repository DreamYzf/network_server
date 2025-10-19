#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstring>
#include "threadpool.hpp"

void handle_client(int cfd, sockaddr_in caddr){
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
        }
        else{
            perror("recv error");
            break;
        }
    }
    close(cfd);
}


int main(){
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if(fd == -1){
        perror("socket creation error");
        return -1;
    }

    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));


    struct sockaddr_in saddr{};
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(9999);
    saddr.sin_addr.s_addr = INADDR_ANY;

    if(bind(fd, (struct sockaddr*)&saddr, sizeof(saddr)) == -1){
        perror("bind error");
        return -1;
    }

    if(listen(fd, 128) == -1){
        perror("listen error");
        return -1;
    }

    printf("Server listening on port 9999 (thread pool mode)...\n");

    ThreadPool pool;

    while(true){
        struct sockaddr_in caddr{};
        socklen_t addrlen = sizeof(caddr);
        int cfd = accept(fd, (struct sockaddr*)&caddr, &addrlen);
        if(cfd == -1){
            perror("accept error");
            continue;
        }
        pool.enqueue(handle_client, cfd, caddr);
    }

    close(fd);

    return 0;
}
