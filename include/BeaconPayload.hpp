#ifndef BEACON_PAYLOAD_HPP
#define BEACON_PAYLOAD_HPP

#include <vector>
#include <cstdint>

class BeaconPayload {
public:
    BeaconPayload(double lat, double lon, double speed); 

    void updateTimestamp();
    std::vector<uint8_t> encode() const;

private:
    double latitude;
    double longitude;
    double speedKmh;
    uint32_t timestamp;        
};  

#endif      