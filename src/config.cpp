#include "config.hpp"

#include <cstdlib>

namespace sis {

namespace {

// Returns the value of an environment variable, or a default if it is not set.
std::string env_or(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return (value != nullptr && *value != '\0') ? std::string(value) : fallback;
}

// Quotes a value for a libpq connection string: 'value', escaping ' and \.
std::string quote(const std::string& value) {
    std::string result = "'";
    for (char c : value) {
        if (c == '\'' || c == '\\') {
            result += '\\';
        }
        result += c;
    }
    result += "'";
    return result;
}

}  // namespace

DbConfig load_db_config_from_env() {
    DbConfig config;
    config.host = env_or("DB_HOST", "localhost");
    config.port = env_or("DB_PORT", "5432");
    config.name = env_or("DB_NAME", "sis_db");
    config.user = env_or("DB_USER", "sis_user");
    config.password = env_or("DB_PASSWORD", "");
    return config;
}

std::string to_connection_string(const DbConfig& config) {
    return "host=" + quote(config.host) +
           " port=" + quote(config.port) +
           " dbname=" + quote(config.name) +
           " user=" + quote(config.user) +
           " password=" + quote(config.password);
}

}  // namespace sis
