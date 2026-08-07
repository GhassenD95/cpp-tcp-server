#pragma once

class Server;

class Connection {
public:
  Connection(int fd, Server *server);

  void handle();

private:
  int fd_;
  Server *server_;
};
