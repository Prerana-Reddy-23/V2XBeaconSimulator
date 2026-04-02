/*#include <iostream>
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
#include <iostream>
#include "ConfigParser.hpp"
#include "BeaconPayload.hpp"
#include "UDPSender.hpp"

int main() {
    ConfigParser config;

    if (!config.load("../config/simulator.ini")) {
        return 1;
    }

    // Create BeaconPayload
    BeaconPayload payload(
        config.getDouble("latitude"),
        config.getDouble("longitude"),
        config.getDouble("speedKmh")
    );

    payload.updateTimestamp();

    auto encoded = payload.encode();

    // Create UDP sender
    UDPSender sender(
        config.getString("multicastIp"),
        config.getInt("port")
    );

    if (sender.send(encoded)) {
        std::cout << "Beacon sent successfully\n";
    } else {
        std::cout << "Failed to send beacon\n";
    }

    return 0;
}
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
#include <iostream>
#include "ConfigParser.hpp"
#include "BeaconPayload.hpp"
#include "UDPSender.hpp"
#include "Logger.hpp"
#include <csignal>
#include <thread>
#include <chrono>
volatile bool running = true;
void signalHandler(int signal)
{
    std::cout << "\nStopping simulator...\n";
    Logger::log("Simulator stopping");

    running = false;
}
int main()
{
    signal(SIGINT, signalHandler);
    std::cout << "V2X Beacon Simulator Started\n";
    Logger::log("Simulator started");

    std::cout << "Loading configuration...\n";

    ConfigParser config;

    if (!config.load("../config/simulator.ini"))
    {
        std::cout << "Failed to load configuration\n";
        Logger::log("Configuration loading failed");
        return 1;
    }

    std::cout << "Configuration loaded successfully\n";
    Logger::log("Configuration loaded successfully");

    std::cout << "\nCreating beacon payload...\n";

   std::cout << "\nCreating beacon payload...\n";

BeaconPayload payload(
    config.getDouble("latitude"),
    config.getDouble("longitude"),
    config.getDouble("speedKmh")
);

payload.updateTimestamp();

    std::cout << "Encoding payload...\n";

    auto encoded = payload.encode();

    UDPSender sender(
        config.getString("multicastIp"),
        config.getInt("port")
    );

    if (sender.send(encoded))
    {
        std::cout << "\nBeacon sent successfully\n";
        Logger::log("Beacon sent successfully");
    }
    else
    {
        std::cout << "\nFailed to send beacon\n";
        Logger::log("Beacon sending failed");
    }

    return 0;
}*/
#include <iostream>
#include <thread>
#include <chrono>
#include <csignal>

#include "ConfigParser.hpp"
#include "BeaconPayload.hpp"
#include "UDPSender.hpp"
#include "Logger.hpp"

volatile bool running = true;

/* Graceful shutdown handler */
void signalHandler(int signal)
{
    std::cout << "\nStopping simulator...\n";
    Logger::log("Simulator stopping");

    running = false;
}
void printEncodedSize(const std::vector<uint8_t>& data)
{
    std::cout << "Encoded packet size: " << data.size() << " bytes\n";
}
#include <cstring>  // for memcpy

void decodePayload(const std::vector<uint8_t>& data)
{
    size_t i = 0;

    std::cout << "\nDecoding Payload:\n";

    while (i < data.size())
    {
        uint8_t type = data[i++];
        uint8_t length = data[i++];

        if (type == 0x01) // latitude
        {
            double value;
            std::memcpy(&value, &data[i], sizeof(double));
            std::cout << "Latitude: " << value << std::endl;
        }
        else if (type == 0x02) // longitude
        {
            double value;
            std::memcpy(&value, &data[i], sizeof(double));
            std::cout << "Longitude: " << value << std::endl;
        }
        else if (type == 0x03) // speed
        {
            double value;
            std::memcpy(&value, &data[i], sizeof(double));
            std::cout << "Speed: " << value << " km/h" << std::endl;
        }
        else if (type == 0x04) // timestamp
        {
            uint32_t value;
            std::memcpy(&value, &data[i], sizeof(uint32_t));
            std::cout << "Timestamp: " << value << std::endl;
        }

        i += length;
    }
}

int main()
{
    signal(SIGINT, signalHandler);

    std::cout << "V2X Beacon Simulator Started\n";
    Logger::log("Simulator started");

    std::cout << "Loading configuration...\n";

    ConfigParser config;

    if (!config.load("../config/simulator.ini"))
    {
        std::cout << "Failed to load configuration\n";
        Logger::log("Configuration load failed");
        return 1;
    }

    std::cout << "Configuration loaded successfully\n";
    Logger::log("Configuration loaded");

    /* Read configuration values */
    double latitude = config.getDouble("latitude");
    double longitude = config.getDouble("longitude");
    double speed = config.getDouble("speedKmh");

    std::string multicastIp = config.getString("multicastIp");
    int port = config.getInt("port");
    int periodMs = config.getInt("periodMs");

    std::cout << "\nCreating beacon payload...\n";

    BeaconPayload payload(latitude, longitude, speed);

    UDPSender sender(multicastIp, port);

    std::cout << "Starting periodic beacon transmission...\n";

    /* Periodic beacon loop */
    while (running)
    {
        payload.updateTimestamp();   

        std::cout << "Encoding payload...\n";

        auto encoded = payload.encode();

        std::cout << "Encoded Payload (HEX): ";
for (auto byte : encoded)
{
    printf("%02X ", byte);
}
std::cout << std::endl;
decodePayload(encoded);

        if (sender.send(encoded))
        {
            std::cout << "Beacon sent successfully\n";
            Logger::log("Beacon sent");
        }
        else
        {
            std::cout << "Beacon send failed\n";
            Logger::log("Beacon send failed");
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(periodMs)
        );
    }

    std::cout << "Cleanup completed\n";
    Logger::log("Simulator stopped");
    auto encoded = payload.encode();
    printEncodedSize(encoded);

    return 0;
}