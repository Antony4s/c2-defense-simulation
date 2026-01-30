#include <iostream>
#include <chrono>
#include <string>

#include "TcpSocket.h"
#include "Protocol.hpp"

using Clock = std::chrono::steady_clock;

int main() {
    TcpSocket server, client;

    server.create();
    server.bind(C2_PORT);
    server.listen();

    std::cout << "[C2] Server running...\n";

    server.accept(client);
    std::cout << "[C2] Unit connected\n";

    Clock::time_point lastHeartbeat = Clock::now();
    bool online = true;

    while (true) {
        std::string msg;
        int bytes = client.receive(msg);

        if (bytes > 0) {
            if (msg.find("HEARTBEAT") != std::string::npos) {
                lastHeartbeat = Clock::now();
                if (!online) {
                    online = true;
                    std::cout << "[C2] Unit ONLINE\n";
                }
                std::cout << "[C2] Heartbeat received\n";
            }
        }

        auto now = Clock::now();
        auto elapsed =
            std::chrono::duration_cast<std::chrono::seconds>(now - lastHeartbeat).count();

        if (online && elapsed > HEARTBEAT_TIMEOUT_SEC) {
            online = false;
            std::cout << "[C2] Unit OFFLINE (timeout)\n";
        }
    }
}
