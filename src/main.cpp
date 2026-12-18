// Student Information System - command-line entry point.
//
// Exit codes: 0 = success, 1 = error (invalid input, not found, database),
//             2 = wrong usage of the command line.

#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "cli.hpp"
#include "config.hpp"
#include "logger.hpp"
#include "student_repository.hpp"
#include "validation.hpp"

namespace {

constexpr int kExitOk = 0;
constexpr int kExitError = 1;
constexpr int kExitUsage = 2;

void print_usage() {
    std::cout
        << "Student Information System (sis) " << SIS_VERSION << "\n\n"
        << "Usage: sis <command> [options]\n\n"
        << "Commands:\n"
        << "  add      --id <id> --name <name> --surname <surname> --dept <department> --email <email>\n"
        << "  list\n"
        << "  get      --id <id>\n"
        << "  update   --id <id> [--name <name>] [--surname <surname>] [--dept <department>] [--email <email>]\n"
        << "  delete   --id <id>\n"
        << "  check-db Test the database connection and create the table if needed\n"
        << "  version  Show the program version\n"
        << "  help     Show this help message\n\n"
        << "Example:\n"
        << "  sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu\n";
}

// Pads text to a fixed width. Counts characters, not bytes, so that
// Turkish letters (2 bytes in UTF-8) do not break the table layout.
std::string pad(const std::string& text, std::size_t width) {
    std::size_t chars = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) {
            ++chars;
        }
    }
    return chars >= width ? text + " " : text + std::string(width - chars, ' ');
}

void print_students(const std::vector<sis::Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    std::cout << pad("ID", 10) << pad("NAME", 16) << pad("SURNAME", 16) << pad("DEPARTMENT", 16)
              << "EMAIL\n";
    for (const auto& s : students) {
        std::cout << pad(std::to_string(s.id), 10) << pad(s.name, 16) << pad(s.surname, 16)
                  << pad(s.department, 16) << s.email << "\n";
    }
    std::cout << students.size() << " student(s)\n";
}

int cmd_add(sis::StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = sis::parse_options(args, {"id", "name", "surname", "dept", "email"});
    sis::Student student;
    student.id = sis::parse_id(sis::require_option(opts, "id"));
    student.name = sis::require_option(opts, "name");
    student.surname = sis::require_option(opts, "surname");
    student.department = sis::require_option(opts, "dept");
    student.email = sis::require_option(opts, "email");
    sis::validate_student(student);

    repo.add(student);
    sis::log(sis::LogLevel::Info, "Student " + std::to_string(student.id) + " added");
    std::cout << "Student " << student.id << " added.\n";
    return kExitOk;
}

int cmd_list(sis::StudentRepository& repo, const std::vector<std::string>& args) {
    sis::parse_options(args, {});
    print_students(repo.list());
    return kExitOk;
}

int cmd_get(sis::StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = sis::parse_options(args, {"id"});
    const int id = sis::parse_id(sis::require_option(opts, "id"));
    const auto student = repo.find(id);
    if (!student) {
        throw sis::StudentNotFound("no student with ID " + std::to_string(id));
    }
    print_students({*student});
    return kExitOk;
}

int cmd_update(sis::StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = sis::parse_options(args, {"id", "name", "surname", "dept", "email"});
    const int id = sis::parse_id(sis::require_option(opts, "id"));

    sis::StudentUpdate changes;
    if (opts.count("name")) {
        sis::validate_name("Name", opts.at("name"));
        changes.name = opts.at("name");
    }
    if (opts.count("surname")) {
        sis::validate_name("Surname", opts.at("surname"));
        changes.surname = opts.at("surname");
    }
    if (opts.count("dept")) {
        sis::validate_department(opts.at("dept"));
        changes.department = opts.at("dept");
    }
    if (opts.count("email")) {
        sis::validate_email(opts.at("email"));
        changes.email = opts.at("email");
    }
    if (changes.empty()) {
        throw sis::UsageError("give at least one field to change (--name, --surname, --dept, --email)");
    }

    repo.update(id, changes);
    sis::log(sis::LogLevel::Info, "Student " + std::to_string(id) + " updated");
    std::cout << "Student " << id << " updated.\n";
    return kExitOk;
}

int cmd_delete(sis::StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = sis::parse_options(args, {"id"});
    const int id = sis::parse_id(sis::require_option(opts, "id"));
    repo.remove(id);
    sis::log(sis::LogLevel::Info, "Student " + std::to_string(id) + " deleted");
    std::cout << "Student " << id << " deleted.\n";
    return kExitOk;
}

int cmd_check_db(sis::StudentRepository& repo, pqxx::connection& conn) {
    repo.ensure_schema();
    pqxx::read_transaction txn{conn};
    const auto version = txn.query_value<std::string>("SELECT version()");
    std::cout << "Connection OK\n"
              << "Server: " << version << "\n"
              << "Table 'students' is ready\n";
    return kExitOk;
}

int run(const std::vector<std::string>& all_args) {
    const std::string command = all_args.empty() ? "help" : all_args[0];
    const std::vector<std::string> args(all_args.begin() + (all_args.empty() ? 0 : 1),
                                        all_args.end());

    if (command == "help" || command == "--help" || command == "-h") {
        print_usage();
        return kExitOk;
    }
    if (command == "version" || command == "--version") {
        std::cout << "sis " << SIS_VERSION << "\n";
        return kExitOk;
    }

    const sis::DbConfig config = sis::load_db_config_from_env();
    pqxx::connection conn{sis::to_connection_string(config)};
    sis::StudentRepository repo{conn};

    if (command == "check-db") return cmd_check_db(repo, conn);

    repo.ensure_schema();
    if (command == "add") return cmd_add(repo, args);
    if (command == "list") return cmd_list(repo, args);
    if (command == "get") return cmd_get(repo, args);
    if (command == "update") return cmd_update(repo, args);
    if (command == "delete") return cmd_delete(repo, args);

    throw sis::UsageError("unknown command '" + command + "'");
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    const std::string command = args.empty() ? "help" : args[0];

    try {
        return run(args);
    } catch (const sis::UsageError& e) {
        std::cerr << "ERROR: " << e.what() << "\nRun 'sis help' to see how to use the program.\n";
        sis::log(sis::LogLevel::Warning, command + ": usage error: " + e.what());
        return kExitUsage;
    } catch (const sis::ValidationError& e) {
        std::cerr << "Invalid input: " << e.what() << "\n";
        sis::log(sis::LogLevel::Warning, command + ": invalid input: " + e.what());
    } catch (const sis::StudentNotFound& e) {
        std::cerr << "Not found: " << e.what() << "\n";
        sis::log(sis::LogLevel::Warning, command + ": " + e.what());
    } catch (const sis::DuplicateStudent& e) {
        std::cerr << "Duplicate: " << e.what() << " (transaction rolled back)\n";
        sis::log(sis::LogLevel::Warning, command + ": " + e.what() + " (rolled back)");
    } catch (const pqxx::broken_connection& e) {
        std::cerr << "ERROR: could not connect to the database: " << e.what() << "\n";
        sis::log(sis::LogLevel::Error, command + ": connection failed: " + e.what());
    } catch (const pqxx::sql_error& e) {
        std::cerr << "Database error: " << e.what() << " (transaction rolled back)\n";
        sis::log(sis::LogLevel::Error, command + ": SQL error: " + e.what());
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << "\n";
        sis::log(sis::LogLevel::Error, command + ": " + e.what());
    }
    return kExitError;
}
