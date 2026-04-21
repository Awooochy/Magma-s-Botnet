#ifndef NTP_H
#define NTP_H

#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")  // Link with Winsock library

class NTP {
public:
    NTP(const std::string& target, int port, int duration);
    void attack();
private:
    std::string target;
    int port;
    int duration;
};

#endif // NTP_H
