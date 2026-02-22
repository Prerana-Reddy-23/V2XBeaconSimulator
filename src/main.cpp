#include <iostream>
#include <thread>
#include <chrono>
#include "ConfigParser.hpp"
#include "BeaconPayload.hpp"
#include "UDPSender.hpp"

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

    UDPSender sender(
        config.getString("multicastIp"),
        config.getInt("port")
    );

    int period = config.getInt("periodMs");

    std::cout << "Starting periodic beacon transmission...\n";

    while (true) {
        payload.updateTimestamp();

        auto encoded = payload.encode();

        if (sender.send(encoded)) {
            std::cout << "Beacon sent\n";
        } else {
            std::cout << "Failed to send beacon\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(period));
    }

    return 0;
}