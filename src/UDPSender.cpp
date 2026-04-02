#include "UDPSender.hpp"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

UDPSender::UDPSender(const std::string& ip, int p)
    : multicastIp(ip), port(p), socketHandle(nullptr)
{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2,2), &wsaData);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (sock == INVALID_SOCKET) {
        std::cerr << "Socket creation failed\n";
        return;
    }

    socketHandle = reinterpret_cast<void*>(sock);    
}

UDPSender::~UDPSender() {
    SOCKET sock = reinterpret_cast<SOCKET>(socketHandle);
    closesocket(sock);
    WSACleanup();
}

bool UDPSender::send(const std::vector<uint8_t>& data) {
    SOCKET sock = reinterpret_cast<SOCKET>(socketHandle);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, multicastIp.c_str(), &addr.sin_addr);   
    

    int result = sendto(
        sock,
        reinterpret_cast<const char*>(data.data()),
        data.size(),
        0,
        reinterpret_cast<sockaddr*>(&addr),
        sizeof(addr)
    );

    return result != SOCKET_ERROR;
}