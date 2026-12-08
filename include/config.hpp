#ifndef SIS_CONFIG_HPP
#define SIS_CONFIG_HPP

#include <string>

namespace sis {

// Database connection settings, read from environment variables.
struct DbConfig {
    std::string host;
    std::string port;
    std::string name;
    std::string user;
    std::string password;
};

// Reads DB_HOST, DB_PORT, DB_NAME, DB_USER and DB_PASSWORD.
// Missing variables fall back to sensible defaults.
DbConfig load_db_config_from_env();

// Builds a libpq connection string such as
// "host='sis-db' port='5432' dbname='sis_db' user='sis_user' password='...'"
std::string to_connection_string(const DbConfig& config);

}  // namespace sis

#endif  // SIS_CONFIG_HPP
