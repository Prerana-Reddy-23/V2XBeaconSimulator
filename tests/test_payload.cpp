#include "BeaconPayload.hpp"
#include <iostream>

void testPayload() {
    std::cout << "=== Payload Tests ===\n";

    // Valid payload
    try {
        BeaconPayload p(17.3, 78.4, 60.0);
        p.updateTimestamp();
        auto data = p.encode();
        std::cout << "Valid payload encoded, size: " << data.size() << "\n";
    } catch (...) {
        std::cout << "Valid payload failed\n";
    }

    //Invalid latitude
    try {
        BeaconPayload p(200, 78.4, 60);
        std::cout << "Invalid latitude test failed\n";
    } catch (...) {
        std::cout << "Invalid latitude handled\n";
    }

    //Invalid longitude
    try {
        BeaconPayload p(17.3, 500, 60);
        std::cout << "Invalid longitude test failed\n";
    } catch (...) {
        std::cout << "Invalid longitude handled\n";
    }

    std::cout << "\n";
}