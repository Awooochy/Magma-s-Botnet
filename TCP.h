#ifndef TCP_H
#define TCP_H

#include <string>

class TCP {
public:
    TCP(const std::string& target, int port, int duration);
    void attack();

private:
    std::string target;
    int port;
    int duration;
    static constexpr int maxRetries = 64;
    static constexpr int messageSize = 512;
    char message[messageSize] = "Flood data - New 3.2 TCP Edition & [ZER0] &";
};

#endif // TCP_H
