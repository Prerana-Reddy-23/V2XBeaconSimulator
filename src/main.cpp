#include <iostream>
#include "ConfigParser.hpp"

int main() {
    ConfigParser config;

    if (!config.load("../config/simulator.ini")) {
        return 1;
    }

    std::cout << "Latitude: " << config.getDouble("latitude") << std::endl;
    std::cout << "Longitude: " << config.getDouble("longitude") << std::endl;
    std::cout << "Speed: " << config.getDouble("speedKmh") << std::endl;
    std::cout << "Multicast IP: " << config.getString("multicastIp") << std::endl;
    std::cout << "Port: " << config.getInt("port") << std::endl;
    std::cout << "Period: " << config.getInt("periodMs") << std::endl;

    return 0;
}