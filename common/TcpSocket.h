#pragma once
#include <string>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <sys/socket.h>
#endif

class TcpSocket {
public:
    TcpSocket();
    ~TcpSocket();

    bool create();
    bool bind(int port);
    bool listen();
    bool accept(TcpSocket& client);
    bool connect(const std::string& host, int port);

    int send(const std::string& msg);
    int receive(std::string& msg);

    void close();

private:
#ifdef _WIN32
    SOCKET socket_fd;
#else
    int socket_fd;
#endif
};
