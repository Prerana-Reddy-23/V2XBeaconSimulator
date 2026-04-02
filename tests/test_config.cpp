#include "ConfigParser.hpp"
#include <iostream>

void testConfig() {
    std::cout << "=== Config Tests ===\n";

    ConfigParser config;

    // Valid file
    try {
        config.load("../config/simulator.ini");
        std::cout << "Valid config loaded\n";
    } catch (...) {
        std::cout << "Failed to load valid config\n";
    }

    // Missing file
    try {
        config.load("wrong.ini");
        std::cout << "Missing file test failed\n";
    } catch (...) {
        std::cout << "Missing file handled\n";
    }

    // Missing key
    try {
        config.getString("invalidKey");
        std::cout << "Missing key test failed\n";
    } catch (...) {
        std::cout << "Missing key handled\n";
    }

    // Invalid int
    try {
        config.getInt("multicastIp"); // wrong type
        std::cout << "Invalid int test failed\n";
    } catch (...) {
        std::cout << "Invalid int handled\n";
    }

    std::cout << "\n";
}