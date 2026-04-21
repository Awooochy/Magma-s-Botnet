#include "Log.h"

std::mutex Log::log_mutex;  // Correct initialization of static member

Log& Log::operator<<(LogLevel level) {
    std::lock_guard<std::mutex> lock(log_mutex);
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    switch (level) {
    case LOG_INFO:
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        std::cout << "LOG: " << stream_.str() << std::endl;
        break;
    case LOG_WARNING:
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        std::cerr << "WARNING: " << stream_.str() << std::endl;
        break;
    case LOG_ERROR:
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
        std::cerr << "ERROR: " << stream_.str() << std::endl;
        break;
    case LOG_DEBUG:
        SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        std::cout << "DEBUG: " << stream_.str() << std::endl;
        break;
    }

    // Reset color to default
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    stream_.str("");  // Clear the stream for the next message
    stream_.clear();  // Clear any error flags
    return *this;
}
