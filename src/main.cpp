#include "Server.h"

int main() {
  Server server(8083);

  server.start();

  return 0;
}
