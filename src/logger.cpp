#include "logger.hpp"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>

namespace sis {

namespace {

const char* level_name(LogLevel level) {
    switch (level) {
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warning:
            return "WARN";
        case LogLevel::Error:
            return "ERROR";
    }
    return "INFO";
}

std::string timestamp() {
    const std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm utc{};
    gmtime_r(&now, &utc);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S UTC", &utc);
    return buffer;
}

// Keeps every log entry on one line (database errors can contain newlines).
std::string one_line(const std::string& text) {
    std::string result;
    for (char c : text) {
        if (c == '\n' || c == '\r' || c == '\t') {
            if (!result.empty() && result.back() != ' ') {
                result += ' ';
            }
        } else {
            result += c;
        }
    }
    while (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }
    return result;
}

}  // namespace

void log(LogLevel level, const std::string& message) {
    const char* path = std::getenv("SIS_LOG_FILE");
    std::ofstream file(path != nullptr && *path != '\0' ? path : "sis.log", std::ios::app);
    if (file) {
        file << timestamp() << " [" << level_name(level) << "] " << one_line(message) << "\n";
    }
}

}  // namespace sis
