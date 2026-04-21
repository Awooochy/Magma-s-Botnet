#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include <mutex>
#include <sstream>
#include <windows.h>  // For Windows console color manipulation

class Log {
public:
    enum LogLevel { LOG_INFO, LOG_WARNING, LOG_ERROR, LOG_DEBUG };

    // Overloading the << operator to take a message and start logging
    template <typename T>
    Log& operator<<(const T& message) {
        stream_ << message;
        return *this;
    }

    // Overload for LogLevel to trigger the actual logging
    Log& operator<<(LogLevel level);

    // Static instance for easy usage
    static Log& out() {
        static Log instance;
        return instance;
    }

private:
    Log() = default;
    std::ostringstream stream_;
    static std::mutex log_mutex;  // Mutex for thread-safe logging
};

#endif // LOGGER_H
