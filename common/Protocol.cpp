#include "Protocol.hpp"
#include <cstring>
#include <stdexcept>

std::vector<uint8_t> Message::serialize() const {
    std::vector<uint8_t> buffer;

    // type
    buffer.push_back(static_cast<uint8_t>(type));

    // unitId length + unitId
    uint16_t idLen = static_cast<uint16_t>(unitId.size());
    buffer.push_back(idLen >> 8);
    buffer.push_back(idLen & 0xFF);
    buffer.insert(buffer.end(), unitId.begin(), unitId.end());

    // timestamp
    for (int i = 0; i < 8; ++i) {
        buffer.push_back((timestamp >> (56 - i * 8)) & 0xFF);
    }

    // payload length + payload
    uint32_t payloadLen = static_cast<uint32_t>(payload.size());
    for (int i = 0; i < 4; ++i) {
        buffer.push_back((payloadLen >> (24 - i * 8)) & 0xFF);
    }
    buffer.insert(buffer.end(), payload.begin(), payload.end());

    return buffer;
}

Message Message::deserialize(const std::vector<uint8_t>& buffer) {
    if (buffer.size() < 15) throw std::runtime_error("Buffer troppo corto");

    size_t offset = 0;

    Message msg;
    msg.type = static_cast<MessageType>(buffer[offset++]);

    // unitId
    uint16_t idLen = (buffer[offset] << 8) | buffer[offset + 1];
    offset += 2;
    msg.unitId = std::string(buffer.begin() + offset, buffer.begin() + offset + idLen);
    offset += idLen;

    // timestamp
    msg.timestamp = 0;
    for (int i = 0; i < 8; ++i) {
        msg.timestamp |= static_cast<uint64_t>(buffer[offset++]) << (56 - i * 8);
    }

    // payload
    uint32_t payloadLen = 0;
    for (int i = 0; i < 4; ++i) {
        payloadLen |= buffer[offset++] << (24 - i * 8);
    }
    msg.payload = std::vector<uint8_t>(buffer.begin() + offset, buffer.begin() + offset + payloadLen);

    return msg;
}
