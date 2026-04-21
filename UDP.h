#ifndef UDP_H
#define UDP_H

#include <string>
class UDP {
public:
    UDP(const std::string& target, int port, int duration);
    void attack();

private:
    std::string target;
    int port;
    int duration;
    static constexpr int maxRetries = 64;
    static constexpr int messageSize = 512;
    char message[messageSize] = "Flood data - New 3.2 UDP Edition & [ZER0] &";
};

#endif