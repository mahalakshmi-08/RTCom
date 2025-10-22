#include "Client.h"
#include "Protocol.h"
#include "Utils.h"

#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <chrono>
#include <thread>
#include <random>

Client::Client(Mode m, const std::string& ip, uint16_t p, uint32_t sensorId)
    : mode(m), serverIp(ip), port(p), sensorId(sensorId), sock(-1), connected(false) {}

Client::~Client() {
    stop();
}

bool Client::start() {
    if (mode == Mode::UDP) {
        sock = socket(AF_INET, SOCK_DGRAM, 0);
        if (sock < 0) {
            std::cerr << "Failed to create UDP socket\n";
            return false;
        }
        connected = true;
        return true;
    } else { // TCP
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            std::cerr << "Failed to create TCP socket\n";
            return false;
        }
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        inet_pton(AF_INET, serverIp.c_str(), &serverAddr.sin_addr);
        if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            std::cerr << "Failed to connect to TCP server\n";
            close(sock);
            return false;
        }
        connected = true;
        return true;
    }
}

void Client::run(uint32_t sendCount, uint32_t intervalMs) {
    if (!connected) {
        std::cerr << "Client not started\n";
        return;
    }

    std::mt19937 rng((unsigned)currentEpochMillis());
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);

    for (uint32_t i = 0; i < sendCount; ++i) {
        uint32_t seq = i + 1;
        uint64_t ts = currentEpochMillis();
        float value = dist(rng);

        auto buf = serializePacket(seq, sensorId, ts, value);
        if (mode == Mode::UDP) {
            sockaddr_in serverAddr{};
            serverAddr.sin_family = AF_INET;
            serverAddr.sin_port = htons(port);
            inet_pton(AF_INET, serverIp.c_str(), &serverAddr.sin_addr);
            ssize_t s = sendto(sock, buf.data(), buf.size(), 0,
                               (sockaddr*)&serverAddr, sizeof(serverAddr));
            if (s < 0) {
                std::cerr << "UDP send failed\n";
            } else {
                std::cout << "UDP SENT seq=" << seq << " value=" << value << std::endl;
            }
        } else {
            ssize_t s = send(sock, buf.data(), buf.size(), 0);
            if (s < 0) {
                std::cerr << "TCP send failed\n";
                break;
            } else {
                // wait for ACK/NACK
                char resp[16];
                ssize_t r = recv(sock, resp, sizeof(resp)-1, 0);
                if (r > 0) {
                    resp[r] = 0;
                    std::cout << "TCP SENT seq=" << seq << " value=" << value << " RESP=" << resp << std::endl;
                } else {
                    std::cout << "TCP SENT seq=" << seq << " value=" << value << " (no response)\n";
                }
            }
        }

        // log locally
        std::string logline = "SENT seq=" + std::to_string(seq) + " sensor=" + std::to_string(sensorId) +
                              " value=" + std::to_string(value);
        logToFile("logs/rtcom_client.log", logline);

        std::this_thread::sleep_for(std::chrono::milliseconds(intervalMs));
    }
}

void Client::stop() {
    if (sock >= 0) close(sock);
    sock = -1;
    connected = false;
}
