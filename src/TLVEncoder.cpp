#include "TLVEncoder.hpp"

void TLVEncoder::addField(uint8_t type, const void* data, uint16_t length) {
    // Add Type
    buffer.push_back(type);

    // Add Length (2 bytes)
    buffer.push_back((length >> 8) & 0xFF);
    buffer.push_back(length & 0xFF);

    // Add Value
    const uint8_t* bytes = static_cast<const uint8_t*>(data);
    buffer.insert(buffer.end(), bytes, bytes + length);
}

std::vector<uint8_t> TLVEncoder::getBuffer() const {
    return buffer;
} 