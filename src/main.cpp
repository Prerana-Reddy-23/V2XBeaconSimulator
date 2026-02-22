#include <iostream>
#include "ConfigParser.hpp"
#include "BeaconPayload.hpp"

int main() {
    ConfigParser config;

    if (!config.load("../config/simulator.ini")) {
        return 1;
    }

    BeaconPayload payload(
        config.getDouble("latitude"),
        config.getDouble("longitude"),
        config.getDouble("speedKmh")
    );

    payload.updateTimestamp();

    auto encoded = payload.encode();

    std::cout << "Encoded payload size: " << encoded.size() << " bytes" << std::endl;

    return 0;
}