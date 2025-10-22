#include "Protocol.h"
#include <cstring>
#include <chrono>
#include <sstream>
#include <arpa/inet.h>

static uint64_t htonll(uint64_t x) {
    // Convert 64-bit to network byte order
    static const int num = 42;
    if (*(const char*)&num == num) {
        // little endian
        uint32_t hi = htonl((uint32_t)(x >> 32));
        uint32_t lo = htonl((uint32_t)(x & 0xFFFFFFFFULL));
        return (((uint64_t)lo) << 32) | hi;
    } else {
        return x;
    }
}

static uint64_t ntohll(uint64_t x) {
    return htonll(x); // symmetric
}

uint64_t currentEpochMillis() {
    using namespace std::chrono;
    auto now = time_point_cast<milliseconds>(system_clock::now());
    return (uint64_t)now.time_since_epoch().count();
}

uint32_t computeChecksum(const uint8_t* data, size_t len) {
    // simple 32-bit additive checksum
    uint32_t sum = 0;
    for (size_t i = 0; i < len; ++i) {
        sum += data[i];
    }
    return sum;
}

std::vector<uint8_t> serializePacket(uint32_t seq, uint32_t sensor_id, uint64_t ts, float value) {
    PacketHeader p;
    p.seq = htonl(seq);
    p.sensor_id = htonl(sensor_id);
    p.ts = htonll(ts);

    // copy float into uint32_t for network order
    uint32_t v;
    static_assert(sizeof(float) == sizeof(uint32_t), "float must be 32-bit");
    std::memcpy(&v, &value, sizeof(float));
    v = htonl(v);
    std::memcpy(&p.value, &v, sizeof(float));

    p.checksum = 0; // temporarily 0 for calculating checksum

    std::vector<uint8_t> buf(sizeof(PacketHeader));
    std::memcpy(buf.data(), &p, sizeof(PacketHeader));

    // compute checksum over bytes except checksum field (last 4 bytes)
    uint32_t cs = computeChecksum(buf.data(), sizeof(PacketHeader) - sizeof(uint32_t));
    uint32_t cs_net = htonl(cs);
    std::memcpy(buf.data() + sizeof(PacketHeader) - sizeof(uint32_t), &cs_net, sizeof(uint32_t));
    return buf;
}

bool deserializePacket(const std::vector<uint8_t>& buf, PacketHeader &outHeader) {
    if (buf.size() < sizeof(PacketHeader)) return false;
    PacketHeader p;
    std::memcpy(&p, buf.data(), sizeof(PacketHeader));

    uint32_t recv_cs_net;
    std::memcpy(&recv_cs_net, buf.data() + sizeof(PacketHeader) - sizeof(uint32_t), sizeof(uint32_t));
    uint32_t recv_cs = ntohl(recv_cs_net);

    uint32_t calc_cs = computeChecksum(buf.data(), sizeof(PacketHeader) - sizeof(uint32_t));
    if (recv_cs != calc_cs) return false;

    // convert all fields to host order
    outHeader.seq = ntohl(p.seq);
    outHeader.sensor_id = ntohl(p.sensor_id);
    outHeader.ts = ntohll(p.ts);

    uint32_t v_net;
    std::memcpy(&v_net, &p.value, sizeof(uint32_t));
    v_net = ntohl(v_net);
    float v_host;
    std::memcpy(&v_host, &v_net, sizeof(float));
    outHeader.value = v_host;

    outHeader.checksum = recv_cs;
    return true;
}

std::string packetToString(const PacketHeader& p) {
    std::ostringstream ss;
    ss << "seq=" << p.seq
       << " sensor=" << p.sensor_id
       << " ts=" << p.ts
       << " value=" << p.value
       << " cs=" << p.checksum;
    return ss.str();
}
