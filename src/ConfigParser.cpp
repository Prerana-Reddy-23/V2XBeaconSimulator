#include "ConfigParser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

bool ConfigParser::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open config file: " << filename << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream iss(line);
        std::string key, value;

        if (std::getline(iss, key, '=') &&
            std::getline(iss, value)) {
            kv[key] = value;
        }
    }

    return true;
}

std::string ConfigParser::getString(const std::string& key) const {
    return kv.at(key);
}

int ConfigParser::getInt(const std::string& key) const {
    return std::stoi(kv.at(key));
}

double ConfigParser::getDouble(const std::string& key) const {
    return std::stod(kv.at(key));
}