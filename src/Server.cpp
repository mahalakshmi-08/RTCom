#include "Server.h"
#include "Protocol.h"
#include "Utils.h"

#include <iostream>
#include <thread>
#include <vector>
#include <cstring>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

Server::Server(uint16_t udp_port, uint16_t tcp_port)
    : udpPort(udp_port), tcpPort(tcp_port), udpSock(-1), tcpSock(-1), running(false) {}

Server::~Server() {
    stop();
}

bool Server::start() {
    running = true;

    // UDP socket
    udpSock = socket(AF_INET, SOCK_DGRAM, 0);
    if (udpSock < 0) {
        std::cerr << "Failed to create UDP socket\n";
        return false;
    }
    sockaddr_in udpAddr{};
    udpAddr.sin_family = AF_INET;
    udpAddr.sin_port = htons(udpPort);
    udpAddr.sin_addr.s_addr = INADDR_ANY;
    if (bind(udpSock, (sockaddr*)&udpAddr, sizeof(udpAddr)) < 0) {
        std::cerr << "Failed to bind UDP socket\n";
        close(udpSock);
        return false;
    }

    // TCP socket
    tcpSock = socket(AF_INET, SOCK_STREAM, 0);
    if (tcpSock < 0) {
        std::cerr << "Failed to create TCP socket\n";
        close(udpSock);
        return false;
    }
    int opt = 1;
    setsockopt(tcpSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in tcpAddr{};
    tcpAddr.sin_family = AF_INET;
    tcpAddr.sin_port = htons(tcpPort);
    tcpAddr.sin_addr.s_addr = INADDR_ANY;
    if (bind(tcpSock, (sockaddr*)&tcpAddr, sizeof(tcpAddr)) < 0) {
        std::cerr << "Failed to bind TCP socket\n";
        close(udpSock);
        close(tcpSock);
        return false;
    }
    if (listen(tcpSock, 5) < 0) {
        std::cerr << "Failed to listen on TCP socket\n";
        close(udpSock);
        close(tcpSock);
        return false;
    }

    // launch threads
    std::thread udpThread(&Server::udpListener, this);
    std::thread tcpThread(&Server::tcpAcceptor, this);
    udpThread.detach();
    tcpThread.detach();

    std::cout << "Server started: UDP port=" << udpPort << " TCP port=" << tcpPort << std::endl;
    return true;
}

void Server::stop() {
    if (!running) return;
    running = false;
    if (udpSock >= 0) close(udpSock);
    if (tcpSock >= 0) close(tcpSock);
    std::cout << "Server stopped\n";
}

void Server::udpListener() {
    constexpr size_t BUF_SZ = sizeof(PacketHeader);
    std::vector<uint8_t> buffer(BUF_SZ);
    sockaddr_in clientAddr;
    socklen_t addrLen = sizeof(clientAddr);

    while (running) {
        ssize_t r = recvfrom(udpSock, buffer.data(), buffer.size(), 0,
                             (sockaddr*)&clientAddr, &addrLen);
        if (r <= 0) {
            if (!running) break;
            continue;
        }
        buffer.resize(r);
        PacketHeader p;
        if (!deserializePacket(buffer, p)) {
            std::string err = "UDP: packet checksum failed or malformed";
            std::cerr << err << std::endl;
            logToFile("logs/rtcom_udp.log", err);
        } else {
            std::string line = "UDP RECEIVED: " + packetToString(p);
            std::cout << line << std::endl;
            logToFile("logs/rtcom_udp.log", line);
        }
        buffer.resize(BUF_SZ);
    }
}

void Server::tcpAcceptor() {
    while (running) {
        sockaddr_in clientAddr;
        socklen_t clLen = sizeof(clientAddr);
        int clientSock = accept(tcpSock, (sockaddr*)&clientAddr, &clLen);
        if (clientSock < 0) {
            if (!running) break;
            continue;
        }
        char addrStr[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(clientAddr.sin_addr), addrStr, INET_ADDRSTRLEN);
        std::string clientIP(addrStr);

        std::thread(&Server::tcpClientHandler, this, clientSock, clientIP).detach();
    }
}

void Server::tcpClientHandler(int clientSock, std::string clientAddr) {
    constexpr size_t BUF_SZ = sizeof(PacketHeader);
    std::vector<uint8_t> buffer(BUF_SZ);

    while (running) {
        ssize_t r = recv(clientSock, buffer.data(), buffer.size(), 0);
        if (r <= 0) break;
        buffer.resize(r);
        PacketHeader p;
        if (!deserializePacket(buffer, p)) {
            std::string err = "TCP[" + clientAddr + "]: packet checksum failed or malformed";
            std::cerr << err << std::endl;
            logToFile("logs/rtcom_tcp.log", err);
            // optionally send NACK
            const char* nack = "NACK";
            send(clientSock, nack, strlen(nack), 0);
        } else {
            std::string line = "TCP[" + clientAddr + "] RECEIVED: " + packetToString(p);
            std::cout << line << std::endl;
            logToFile("logs/rtcom_tcp.log", line);
            // send ACK
            const char* ack = "ACK";
            send(clientSock, ack, strlen(ack), 0);
        }
        buffer.resize(BUF_SZ);
    }
    close(clientSock);
}
