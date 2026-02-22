#ifndef UDP_SENDER_HPP
#define UDP_SENDER_HPP

#include <vector>
#include <cstdint>
#include <string>

class UDPSender {
public:
    UDPSender(const std::string& ip, int port);
    ~UDPSender();

    bool send(const std::vector<uint8_t>& data);

private:
    std::string multicastIp;
    int port;

    void* socketHandle;  // we will cast internally
};

#endif