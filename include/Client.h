#ifndef RTCOM_CLIENT_H
#define RTCOM_CLIENT_H
#include <cstdint> 
#include <string>

enum class Mode { UDP, TCP };

class Client {
public:
    Client(Mode mode, const std::string& serverIp, uint16_t port, uint32_t sensorId);
    ~Client();

    bool start();   // prepares sockets etc.
    void run(uint32_t sendCount, uint32_t intervalMs); // sends sendCount packets at intervalMs ms
    void stop();

private:
    Mode mode;
    std::string serverIp;
    uint16_t port;
    uint32_t sensorId;
    int sock;
    bool connected;
};

#endif
