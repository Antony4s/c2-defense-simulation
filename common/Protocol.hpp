#pragma once
#include <string>
#include <vector>
#include <cstdint>

// ----------------------
// Constants
constexpr int C2_PORT = 5000;
constexpr int MY_BUFFER_SIZE = 1024;
constexpr int HEARTBEAT_INTERVAL_SEC = 2;
constexpr int HEARTBEAT_TIMEOUT_SEC = 5;

// ----------------------
// Protocol types
enum class MessageType : uint8_t {
    HELLO = 0,
    ACK = 1,
    HEARTBEAT = 2,
    COMMAND = 3,
    STATUS_UPDATE = 4
};

// ----------------------
// Message structure
struct Message {
    MessageType type;
    std::string unitId;
    uint64_t timestamp;
    std::vector<uint8_t> payload; // generic binary payload

    // Serialize to TCP buffer
    std::vector<uint8_t> serialize() const;

    // Deserialize from TCP buffer
    static Message deserialize(const std::vector<uint8_t>& buffer);
};
