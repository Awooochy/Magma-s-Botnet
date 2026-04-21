#ifndef RDP_H
#define RDP_H

#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")  // Link with Winsock library

class RDP {
public:
    RDP(const std::string& target, int port, int duration);
    void attack();
private:
    std::string target;
    int port;
    int duration;
};

#endif // RDP_H
