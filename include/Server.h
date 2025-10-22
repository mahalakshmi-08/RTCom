#ifndef RTCOM_SERVER_H
#define RTCOM_SERVER_H

#include <string>
#include <atomic>

class Server {
public:
    Server(uint16_t udp_port = 9000, uint16_t tcp_port = 9001);
    ~Server();

    // start server threads
    bool start();
    // stop server threads
    void stop();

private:
    void udpListener();
    void tcpAcceptor();
    void tcpClientHandler(int clientSock, std::string clientAddr);

    uint16_t udpPort;
    uint16_t tcpPort;
    int udpSock;
    int tcpSock;
    std::atomic<bool> running;
};

#endif // RTCOM_SERVER_H
