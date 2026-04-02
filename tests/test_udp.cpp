#include "TLVEncoder.hpp"
#include <iostream>

void testTLV() {
    std::cout << "=== TLV Tests ===\n";

    TLVEncoder encoder;

    double value = 12.34;

    // Valid encoding
    try {
        encoder.addField(0x01, &value, sizeof(value));
        auto buffer = encoder.getBuffer();
        std::cout << "TLV encoding success, size: " << buffer.size() << "\n";
    } catch (...) {
        std::cout << "TLV encoding failed\n";
    }

    //Invalid field
    try {
        encoder.addField(0x02, nullptr, 0);
        std::cout << "Invalid TLV test failed\n";
    } catch (...) {
        std::cout << "Invalid TLV handled\n";
    }

    std::cout << "\n";
}