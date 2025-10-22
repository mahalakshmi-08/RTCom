#include "Client.h"
#include <iostream>
#include <string>
#include <cstdint> 

int main(int argc, char* argv[]) {
    if (argc != 7) {
        std::cerr << "Usage: ./rtcom_client <mode: udp|tcp> <server_ip> <port> <sensor_id> <send_count> <interval_ms>\n";
        return 1;
    }

    std::string modeStr = argv[1];
    Mode mode = (modeStr == "udp") ? Mode::UDP : Mode::TCP;
    std::string serverIp = argv[2];
    uint16_t port = static_cast<uint16_t>(std::stoi(argv[3]));
    uint32_t sensorId = static_cast<uint32_t>(std::stoi(argv[4]));
    uint32_t sendCount = static_cast<uint32_t>(std::stoi(argv[5]));
    uint32_t intervalMs = static_cast<uint32_t>(std::stoi(argv[6]));

    Client client(mode, serverIp, port, sensorId);
    if (!client.start()) {
        std::cerr << "Failed to start client" << std::endl;
        return 1;
    }

    client.run(sendCount, intervalMs);
    client.stop();
    return 0;
}
