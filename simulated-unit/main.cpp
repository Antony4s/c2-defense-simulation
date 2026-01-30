#include <iostream>
#include <thread>
#include <chrono>

#include "TcpSocket.h"
#include "Protocol.hpp"

int main() {
    std::cout << "[UNIT] Connected to C2\n";

    TcpSocket sock;
    sock.create();

    if (!sock.connect("127.0.0.1", C2_PORT)) {
        std::cout << "[UNIT] Connection failed\n";
        return 1;
    }

    while (true) {
        sock.send("HEARTBEAT UNIT_01");
        std::cout << "[UNIT] Heartbeat sent\n";
        std::this_thread::sleep_for(
            std::chrono::seconds(HEARTBEAT_INTERVAL_SEC));
    }
}
