#ifndef SSH_H
#define SSH_H

#include <string>
#include <vector>

class SSH {
public:
    SSH(const std::string& target, int port, int duration);
    void attack();

private:
    std::string target;
    int port;
    int duration;


    std::string get_random_name();
};
#endif // SSH_H
