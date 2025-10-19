#include "epoll.hpp"
#include <unistd.h>
#include <cstring>
#include <stdexcept>

Epoll::Epoll(size_t init_event_size) : epoll_fd_(-1){
    epoll_fd_ = epoll_create1(0);
    if(epoll_fd_ == -1){
        throw std::runtime_error("epoll_createl failed");
    }

    events_.resize(init_event_size);
}

Epoll::~Epoll(){
    if(epoll_fd_ != -1){
        close(epoll_fd_);
    }
}

int Epoll::add_fd(int fd, uint32_t events){
    epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.data.fd = fd;
    ev.events = events;
    return epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, fd, &ev);
}

int Epoll::mod_fd(int fd, uint32_t events){
    epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.data.fd = fd;
    ev.events = events;
    return epoll_ctl(epoll_fd_, EPOLL_CTL_MOD, fd, &ev);
}

int Epoll::del_fd(int fd){
    return epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, fd, nullptr);
}

int Epoll::wait(int timeout_ms){
    int num_events = epoll_wait(
            epoll_fd_,
            events_.data(),
            static_cast<int>(events_.size()),
            timeout_ms
            );

    if(num_events == static_cast<int>(events_.size())){
        events_.resize(events_.size() * 2);
    }

    return num_events;
}
