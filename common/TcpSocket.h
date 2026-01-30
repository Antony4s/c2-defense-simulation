#pragma once
#include <string>
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#define BUFFER_SIZE 4096

class TcpSocket {
public:
    TcpSocket();
    ~TcpSocket();

    bool create();
    bool bind(int port);
    bool listen();
    bool accept(TcpSocket& client);
    bool connect(const std::string& host, int port);

    // string-based send/receive (legacy)
    int send(const std::string& msg);
    int receive(std::string& msg);

    // binary-based send/receive (new)
    int send(const std::vector<uint8_t>& buffer);
    int receive(std::vector<uint8_t>& buffer);

    void close();

private:
#ifdef _WIN32
    SOCKET socket_fd;
#else
    int socket_fd;
#endif
};
