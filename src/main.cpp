// Student Information System - command-line entry point.
//
// Week 2: only "help", "version" and "check-db" are available.
// CRUD commands (add, list, update, delete) will be added in Week 3.

#include <exception>
#include <iostream>
#include <string>

#include <pqxx/pqxx>

#include "config.hpp"

namespace {

void print_usage() {
    std::cout << "Student Information System (sis) " << SIS_VERSION << "\n\n"
              << "Usage: sis <command>\n\n"
              << "Commands:\n"
              << "  help        Show this help message\n"
              << "  version     Show the program version\n"
              << "  check-db    Test the connection to PostgreSQL\n";
}

// Connects to PostgreSQL and prints the server version.
int check_db() {
    const sis::DbConfig config = sis::load_db_config_from_env();
    std::cout << "Connecting to PostgreSQL at " << config.host << ":" << config.port
              << " (database: " << config.name << ", user: " << config.user << ")...\n";

    try {
        pqxx::connection conn{sis::to_connection_string(config)};
        pqxx::work txn{conn};
        const auto version = txn.query_value<std::string>("SELECT version()");
        txn.commit();

        std::cout << "Connection OK\n" << "Server: " << version << "\n";
        return 0;
    } catch (const pqxx::broken_connection& e) {
        std::cerr << "ERROR: could not connect to the database: " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << "\n";
    }
    return 1;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 0;
    }

    const std::string command = argv[1];

    if (command == "help" || command == "--help" || command == "-h") {
        print_usage();
        return 0;
    }
    if (command == "version" || command == "--version") {
        std::cout << "sis " << SIS_VERSION << "\n";
        return 0;
    }
    if (command == "check-db") {
        return check_db();
    }

    std::cerr << "ERROR: unknown command '" << command << "'\n\n";
    print_usage();
    return 1;
}
