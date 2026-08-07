#include "Server.h"

#include <algorithm>
#include <netinet/in.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

#include <iostream>

#include "Connection.h"

Server::Server(int port) : port_(port), socket_fd_(-1) {}

void Server::setupSocket() {
  socket_fd_ = socket(AF_INET, SOCK_STREAM, 0);

  if (socket_fd_ == -1) {
    perror("socket");
    exit(1);
  }
}

void Server::addConnection(int fd) {
  std::lock_guard<std::mutex> lock(mutex_);

  client_fds_.push_back(fd);

  std::cout << "clients connected: " << client_fds_.size() << "\n";
}

void Server::removeConnection(int fd) {
  std::lock_guard<std::mutex> lock(mutex_);

  auto it = std::find(client_fds_.begin(), client_fds_.end(), fd);
  if (it != client_fds_.end()) {
    client_fds_.erase(it);
  }

  std::cout << "clients connected: " << client_fds_.size() << "\n";
}

void Server::broadcast(int sender_fd, const char *buffer, int len) {
  std::lock_guard<std::mutex> lock(mutex_);

  for (int fd : client_fds_) {
    if (fd != sender_fd) {
      send(fd, buffer, len, 0);
    }
  }
}

void Server::start() {
  setupSocket();

  sockaddr_in address{};

  address.sin_family = AF_INET;
  address.sin_port = htons(port_);
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  int result = bind(socket_fd_, (sockaddr *)&address, sizeof(address));

  if (result == -1) {
    perror("bind");
    exit(1);
  }

  if (listen(socket_fd_, 10) == -1) {
    perror("listen");
    exit(1);
  }

  std::cout << "Server listening on port " << port_ << "\n";

  while (true) {

    sockaddr_in client_address{};

    socklen_t client_size = sizeof(client_address);

    int client_fd =
        accept(socket_fd_, (sockaddr *)&client_address, &client_size);

    if (client_fd == -1) {
      perror("accept");
      exit(1);
    }

    addConnection(client_fd);

    std::thread([client_fd, this] {
      Connection connection(client_fd, this);

      connection.handle();
    }).detach();
  }
}
