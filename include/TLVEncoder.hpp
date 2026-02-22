#ifndef TLV_ENCODER_HPP
#define TLV_ENCODER_HPP

#include <vector>
#include <cstdint>

class TLVEncoder {
public:
    void addField(uint8_t type, const void* data, uint16_t length);
    std::vector<uint8_t> getBuffer() const;

private:
    std::vector<uint8_t> buffer;
};

#endif