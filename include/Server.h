#pragma once

#include <mutex>
#include <vector>

class Server {
public:
  Server(int port);

  void start();

  void addConnection(int fd);
  void removeConnection(int fd);
  void broadcast(int sender_fd, const char *buffer, int len);

private:
  int port_;
  int socket_fd_;

  std::vector<int> client_fds_;
  std::mutex mutex_;

  void setupSocket();
};
