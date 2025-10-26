#include <arpa/inet.h>
#include <errno.h>
#include <iostream>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static void msg(std::string message) { std::cout << message << std::endl; }
static void do_something(int connfd) {
  char rbuf[68] = {};
  ssize_t n = read(connfd, rbuf, sizeof(rbuf) - 1);
  if (n < 0) {
    msg("read() error");
    return;
  }
  std::cout << "Client says: " << rbuf << std::endl;

  char wbuf[] = "world";
  write(connfd, wbuf, strlen(wbuf));
}

static void die(const char *msg) {
  int err = errno;
  fprintf(stderr, "[%d] %s\n", err, msg);
  abort();
}

int main() {
  // create a socket
  int fd = socket(AF_INET, SOCK_STREAM,
                  0); // obtaining a socket handle, takes in 3 arguments - ipv4
                      // or ipv6, Socket type, and Protocol
  int val = 1;
  // int setsockopt(int socket, int level, int option_name, const void
  // *option_value, socklen_t option_len);

  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val,
             sizeof(val)); // setsockopt() helps to configure the socket

  // bind
  struct sockaddr_in addr = {};
  addr.sin_family = AF_INET;       // ipv4 or ipv6
  addr.sin_port = htons(1234);     // port
  addr.sin_addr.s_addr = htonl(0); // holds the IP address, currently 0.0.0.0
                                   // accept from all ip addresses
  int rv = bind(fd, (const struct sockaddr *)&addr,
                sizeof(addr)); // need to typecast addr to struct sock_addr as
                               // that's what the function expects

  if (rv) // If bind fails, rv will be nonzero, and the code calls
          // die("bind()");.
    die("bind()");

  // listen
  rv = listen(fd, SOMAXCONN); // 2nd argument is the size of the connection
                              // queue
  if (rv) {
    die("listen()");
  }

  while (true) {
    // accept a request
    struct sockaddr_in client_addr = {};
    socklen_t addrlen = sizeof(client_addr);
    int connfd = accept(fd, (struct sockaddr *)&client_addr, &addrlen);

    if (connfd < 0)
      continue; // error

    do_something(connfd); // perform some function after accepting the request
    close(connfd);        // close connection
  }
}
