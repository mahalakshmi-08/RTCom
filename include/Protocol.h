#ifndef RTCOM_PROTOCOL_H
#define RTCOM_PROTOCOL_H

#include <cstdint>
#include <vector>
#include <string>

#pragma pack(push,1)
struct PacketHeader {
    uint32_t seq;        // sequence number
    uint32_t sensor_id;  // sensor id
    uint64_t ts;         // epoch ms timestamp
    float value;         // sensor reading
    uint32_t checksum;   // checksum over previous fields
};
#pragma pack(pop)

// Serialize/deserialize helpers
std::vector<uint8_t> serializePacket(uint32_t seq, uint32_t sensor_id, uint64_t ts, float value);
bool deserializePacket(const std::vector<uint8_t>& buf, PacketHeader &outHeader);

// checksum (simple additive)
uint32_t computeChecksum(const uint8_t* data, size_t len);

// utilities
uint64_t currentEpochMillis();

// human readable packet
std::string packetToString(const PacketHeader& p);

#endif // RTCOM_PROTOCOL_H
