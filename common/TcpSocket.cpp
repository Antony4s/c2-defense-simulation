#include "TcpSocket.h"
#include <iostream>
#include <cstring>
#include "Protocol.hpp"

#ifdef _WIN32
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#endif

TcpSocket::TcpSocket() : socket_fd(-1) {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
}

TcpSocket::~TcpSocket() {
    close();
#ifdef _WIN32
    WSACleanup();
#endif
}

bool TcpSocket::create() {
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    return socket_fd != -1;
}

bool TcpSocket::bind(int port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    return ::bind(socket_fd, (sockaddr*)&addr, sizeof(addr)) == 0;
}

bool TcpSocket::listen() {
    return ::listen(socket_fd, 5) == 0;
}

// --------------------------
// Accept returns true if client connected successfully
bool TcpSocket::accept(TcpSocket& client) {
    sockaddr_in addr{};
    socklen_t len = sizeof(addr);
    client.socket_fd = ::accept(socket_fd, (sockaddr*)&addr, &len);
    return client.socket_fd != -1;
}

bool TcpSocket::connect(const std::string& host, int port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, host.c_str(), &addr.sin_addr);

    return ::connect(socket_fd, (sockaddr*)&addr, sizeof(addr)) == 0;
}

// --------------------------
// Legacy string-based send/receive
int TcpSocket::send(const std::string& msg) {
    return ::send(socket_fd, msg.c_str(), (int)msg.size(), 0);
}

int TcpSocket::receive(std::string& msg) {
    char buffer[MY_BUFFER_SIZE]{};
    int bytes = ::recv(socket_fd, buffer, MY_BUFFER_SIZE, 0);
    if (bytes > 0)
        msg.assign(buffer, bytes);
    return bytes;
}

// --------------------------
// Binary send/receive for Messages
int TcpSocket::send(const std::vector<uint8_t>& buffer) {
    return ::send(socket_fd, reinterpret_cast<const char*>(buffer.data()), (int)buffer.size(), 0);
}

int TcpSocket::receive(std::vector<uint8_t>& buffer) {
    char temp[MY_BUFFER_SIZE]{};
    int bytes = ::recv(socket_fd, temp, MY_BUFFER_SIZE, 0);
    if (bytes > 0)
        buffer.assign(temp, temp + bytes);
    return bytes;
}

void TcpSocket::close() {
#ifdef _WIN32
    if (socket_fd != INVALID_SOCKET) {
        closesocket(socket_fd);
        socket_fd = INVALID_SOCKET;
    }
#else
    if (socket_fd >= 0) {
        ::close(socket_fd);
        socket_fd = -1;
    }
#endif
}
