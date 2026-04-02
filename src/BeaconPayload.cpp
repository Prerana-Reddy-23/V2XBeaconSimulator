#include "BeaconPayload.hpp"
#include "TLVEncoder.hpp"
#include <chrono>
#include <stdexcept>

BeaconPayload::BeaconPayload(double lat, double lon, double speed) {
    if (lat < -90 || lat > 90) {
        throw std::invalid_argument("Invalid latitude");
    }
    if (lon < -180 || lon > 180) {
        throw std::invalid_argument("Invalid longitude");
    }

    latitude = lat;
    longitude = lon;
    speedKmh = speed;
    timestamp = 0;
}

void BeaconPayload::updateTimestamp() {
    using namespace std::chrono;

    auto now = system_clock::now();
    auto sec = duration_cast<seconds>(now.time_since_epoch()).count();

    timestamp = static_cast<uint32_t>(sec);
}

std::vector<uint8_t> BeaconPayload::encode() const {
    TLVEncoder encoder;

    encoder.addField(0x01, &latitude, sizeof(latitude));
    encoder.addField(0x02, &longitude, sizeof(longitude));
    encoder.addField(0x03, &speedKmh, sizeof(speedKmh));
    encoder.addField(0x04, &timestamp, sizeof(timestamp));

    return encoder.getBuffer();
}
/*#include "BeaconPayload.hpp"
#include "TLVEncoder.hpp"
#include <chrono>
#include <cstring>

BeaconPayload::BeaconPayload(double lat, double lon, double speed)
    : latitude(lat), longitude(lon), speedKmh(speed), timestamp(0) {}

void BeaconPayload::updateTimestamp() {
    using namespace std::chrono;

    auto now = system_clock::now();
    auto sec = duration_cast<std::chrono::seconds>(
                   now.time_since_epoch()
               ).count();

    timestamp = static_cast<uint32_t>(sec);
}*/

/*std::vector<uint8_t> BeaconPayload::encode() const {
    std::vector<uint8_t> buffer;

    auto appendBytes = [&buffer](const void* data, size_t size) {
        const uint8_t* bytes = static_cast<const uint8_t*>(data);
        buffer.insert(buffer.end(), bytes, bytes + size);
    };

    appendBytes(&latitude, sizeof(latitude));
    appendBytes(&longitude, sizeof(longitude));
    appendBytes(&speedKmh, sizeof(speedKmh));
    appendBytes(&timestamp, sizeof(timestamp));

    return buffer;
}*/

/*std::vector<uint8_t> BeaconPayload::encode() const {
    TLVEncoder encoder;

    encoder.addField(0x01, &latitude, sizeof(latitude));
    encoder.addField(0x02, &longitude, sizeof(longitude));
    encoder.addField(0x03, &speedKmh, sizeof(speedKmh));
    encoder.addField(0x04, &timestamp, sizeof(timestamp));

    return encoder.getBuffer();
}*/