#ifndef HTTP_H
#define HTTP_H

#include <string>

class HTTP {
public:
    HTTP(const std::string& target, int port, int duration);
    void attack();

private:
    std::string target;
    int port;
    int duration;
    static constexpr int maxRetries = 64;

};

#endif // HTTP_H
