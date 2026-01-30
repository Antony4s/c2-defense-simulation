#include <iostream>
#include <chrono>
#include <string>
#include <unordered_map>
#include <mutex>
#include <thread>
#include "TcpSocket.h"
#include "Protocol.hpp"
#include "UnitInfo.h"

using Clock = std::chrono::steady_clock;

// ----------------------
// Global unit registry
std::unordered_map<std::string, UnitInfo> g_units;
std::mutex g_unitsMutex;

// ----------------------
// Handle a single client connection
void handleClient(TcpSocket* client) {
    while (true) {
        std::vector<uint8_t> buffer;
        int bytes = client->receive(buffer);
        if (bytes <= 0) {
            std::cout << "[C2] Client disconnected\n";
            break;
        }

        try {
            Message msg = Message::deserialize(buffer);

            switch (msg.type) {
            case MessageType::HEARTBEAT: {
                std::lock_guard<std::mutex> lock(g_unitsMutex);
                auto& unit = g_units[msg.unitId];
                unit.unitId = msg.unitId;
                unit.state = UnitState::ONLINE;
                unit.lastHeartbeat = Clock::now();

                std::cout << "[C2] Heartbeat received from "
                    << msg.unitId << std::endl;
                break;
            }

            case MessageType::HELLO: {
                std::cout << "[C2] HELLO received from "
                    << msg.unitId << std::endl;

                Message ack;
                ack.type = MessageType::ACK;
                ack.unitId = "C2";
                ack.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                    Clock::now().time_since_epoch())
                    .count();
                client->send(ack.serialize());
                break;
            }

            default:
                std::cout << "[C2] Unknown message type received\n";
                break;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "[C2][ERROR] Failed to parse message: "
                << e.what() << std::endl;
        }
    }

    client->close();
    delete client; // libera memoria
}

// ----------------------
// Main
int main() {
    TcpSocket server;

    if (!server.create() || !server.bind(C2_PORT) || !server.listen()) {
        std::cerr << "[C2][ERROR] Failed to start server\n";
        return 1;
    }

    std::cout << "[C2] Server running on port " << C2_PORT << "...\n";

    // Watchdog thread
    std::thread watchdog([]() {
        const auto timeout = std::chrono::seconds(HEARTBEAT_TIMEOUT_SEC);
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            auto now = Clock::now();
            std::lock_guard<std::mutex> lock(g_unitsMutex);

            for (auto& [id, unit] : g_units) {
                if (unit.state == UnitState::ONLINE &&
                    now - unit.lastHeartbeat > timeout) {
                    unit.state = UnitState::LOST;
                    std::cout << "[C2][WARN] Unit " << id
                        << " LOST (heartbeat timeout)\n";
                }
            }
        }
        });

    // Main loop: accept multiple clients
    while (true) {
        TcpSocket* client = new TcpSocket();
        if (server.accept(*client)) {
            std::cout << "[C2] New client connected\n";
            std::thread(handleClient, client).detach();
        }
        else {
            delete client;
            std::cerr << "[C2][ERROR] Failed to accept client\n";
        }
    }

    watchdog.join();
    return 0;
}
