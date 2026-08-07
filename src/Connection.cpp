#include "Connection.h"

#include <sys/socket.h>
#include <unistd.h>

#include <iostream>

#include "Server.h"

Connection::Connection(int fd, Server *server) : fd_(fd), server_(server) {}

void Connection::handle() {
  char buffer[1024];

  while (true) {
    int bytes_received = recv(fd_, buffer, sizeof(buffer), 0);

    if (bytes_received <= 0) {
      break;
    }

    server_->broadcast(fd_, buffer, bytes_received);
  }

  close(fd_);
  server_->removeConnection(fd_);
}
