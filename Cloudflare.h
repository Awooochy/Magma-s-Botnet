#ifndef CLOUDFLARE_H
#define CLOUDFLARE_H

#include <string>

class Cloudflare {
public:
    Cloudflare(const std::string& target, int port, int duration);
    void attack();

private:
    std::string target;
    int port;
    int duration;
    static constexpr int maxRetries = 64;

};

#endif // CLOUDFLARE_H
