#include <iostream>
#include <thread>
#include <chrono>
#include "TcpSocket.h"
#include "Protocol.hpp"

int main(int argc, char* argv[]) {
	std::string unitId = "UNIT_01"; //Default Unit ID

    if (argc > 1) {
        unitId = argv[1]; // usa primo argomento come ID
    }

    TcpSocket sock;
    sock.create();

    if (!sock.connect("127.0.0.1", C2_PORT)) {
        std::cerr << "[UNIT] Connection failed\n";
        return 1;
    }

    std::cout << "[UNIT] Connected to C2\n";

    // Send HELLO once at startup
    Message helloMsg;
    helloMsg.type = MessageType::HELLO;
    helloMsg.unitId = unitId;
    helloMsg.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch())
        .count();
    sock.send(helloMsg.serialize());
    std::cout << "[UNIT] HELLO sent\n";

    // Main loop: send periodic heartbeats
    while (true) {
        Message hb;
        hb.type = MessageType::HEARTBEAT;
        hb.unitId = unitId;
        hb.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count();

        sock.send(hb.serialize());
        std::cout << "[UNIT] Heartbeat sent\n";

        std::this_thread::sleep_for(std::chrono::seconds(HEARTBEAT_INTERVAL_SEC));
    }

    return 0;
}
