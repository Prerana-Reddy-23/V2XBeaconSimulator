#include "BeaconPayload.hpp"
#include "TLVEncoder.hpp"
#include <chrono>
#include <cstring>

BeaconPayload::BeaconPayload(double lat, double lon, double speed)
    : latitude(lat), longitude(lon), speedKmh(speed), timestamp(0) {}

void BeaconPayload::updateTimestamp() {
    using namespace std::chrono;
    auto now = system_clock::now();
    auto seconds = duration_cast<std::chrono::seconds>(now.time_since_epoch()).count();
    timestamp = static_cast<uint32_t>(seconds);
}

std::vector<uint8_t> BeaconPayload::encode() const {
    TLVEncoder encoder;

    encoder.addField(0x01, &latitude, sizeof(latitude));
    encoder.addField(0x02, &longitude, sizeof(longitude));
    encoder.addField(0x03, &speedKmh, sizeof(speedKmh));
    encoder.addField(0x04, &timestamp, sizeof(timestamp));

    return encoder.getBuffer();
}