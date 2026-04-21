#ifndef HTTPBYPASS_H
#define HTTPBYPASS_H

#include <string>

class HTTPBypass {
public:
    HTTPBypass(const std::string& target, int port, int duration);
    void attack();

private:
    std::string target;
    int port;
    int duration;
    static constexpr int maxRetries = 64;

};

#endif // HTTPBYPASS_H
