#pragma once
#include <string>
#include <map>
using namespace std;
class ConfigParser {
public:
    bool load(const string& filename);

    string getString(const string& key) const;
    int getInt(const string& key) const;
    double getDouble(const string& key) const;

private:
    map<string, string> kv;
};