#ifndef EPOLL_HPP
#define EPOLL_HPP

#include <sys/epoll.h>
#include <vector>
#include <cstdint>

class Epoll{
    private:
        int epoll_fd_;
        std::vector<epoll_event> events_;

    public:
        explicit Epoll(size_t init_event_size = 1024);

        ~Epoll();

        Epoll(const Epoll&) = delete;
        Epoll& operator=(const Epoll&) = delete;

        int add_fd(int fd, uint32_t events);

        int mod_fd(int fd, uint32_t events);

        int del_fd(int fd);

        int wait(int timeout_ms = -1);

        const std::vector<epoll_event>& get_events() const { return events_; }

};

#endif
