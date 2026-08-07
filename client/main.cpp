#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include <iostream>

int main() {

  // create socket
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

  // create server address
  sockaddr_in address{};

  address.sin_family = AF_INET;
  address.sin_port = htons(8083);
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  // connect
  int result = connect(socket_fd, (sockaddr *)&address, sizeof(address));

  char buffer[1024];

  std::string message;

  while (std::getline(std::cin, message)) {

    send(socket_fd, message.c_str(), message.size(), 0);

    int received_bytes = recv(socket_fd, buffer, sizeof(buffer) - 1, 0);

    if (received_bytes > 0) {
      buffer[received_bytes] = '\0';

      std::cout << "Server replied: " << buffer << "\n";
    }
  }

  close(socket_fd);
  return 0;
}
