#pragma once
#include <string>
#include <map>

class ConfigParser {
public:
    bool load(const std::string& filename);
    std::string getString(const std::string& key) const;
    int getInt(const std::string& key) const;
    double getDouble(const std::string& key) const;

private:
    std::map<std::string, std::string> kv;
};