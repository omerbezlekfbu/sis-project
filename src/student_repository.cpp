#include "student_repository.hpp"

#include <regex>

namespace sis {

namespace {

Student to_student(const pqxx::row& row) {
    Student student;
    student.id = row["id"].as<int>();
    student.name = row["name"].as<std::string>();
    student.surname = row["surname"].as<std::string>();
    student.department = row["department"].as<std::string>();
    student.email = row["email"].as<std::string>();
    return student;
}

}  // namespace

StudentRepository::StudentRepository(pqxx::connection& connection, std::string table)
    : connection_(connection) {
    // The table name cannot be a query parameter, so only simple names are allowed.
    static const std::regex valid_name("^[a-z_][a-z0-9_]*$");
    if (!std::regex_match(table, valid_name)) {
        throw std::invalid_argument("invalid table name: " + table);
    }
    table_ = connection_.quote_name(table);
}

void StudentRepository::ensure_schema() {
    pqxx::work txn{connection_};
    txn.exec(
        "CREATE TABLE IF NOT EXISTS " + table_ + " ("
        "  id          INTEGER      PRIMARY KEY CHECK (id > 0),"
        "  name        VARCHAR(50)  NOT NULL,"
        "  surname     VARCHAR(50)  NOT NULL,"
        "  department  VARCHAR(50)  NOT NULL,"
        "  email       VARCHAR(100) NOT NULL UNIQUE,"
        "  created_at  TIMESTAMPTZ  NOT NULL DEFAULT now()"
        ")");
    txn.commit();
}

void StudentRepository::add(const Student& student) {
    pqxx::work txn{connection_};

    if (!txn.exec("SELECT 1 FROM " + table_ + " WHERE id = $1", pqxx::params{student.id}).empty()) {
        throw DuplicateStudent("a student with ID " + std::to_string(student.id) + " already exists");
    }
    if (!txn.exec("SELECT 1 FROM " + table_ + " WHERE email = $1", pqxx::params{student.email})
             .empty()) {
        throw DuplicateStudent("the e-mail " + student.email + " is already used");
    }

    txn.exec("INSERT INTO " + table_ +
                 " (id, name, surname, department, email) VALUES ($1, $2, $3, $4, $5)",
             pqxx::params{student.id, student.name, student.surname, student.department,
                          student.email})
        .no_rows();
    txn.commit();
}

std::vector<Student> StudentRepository::list() {
    pqxx::read_transaction txn{connection_};
    const pqxx::result result =
        txn.exec("SELECT id, name, surname, department, email FROM " + table_ + " ORDER BY id");

    std::vector<Student> students;
    students.reserve(result.size());
    for (const auto& row : result) {
        students.push_back(to_student(row));
    }
    return students;
}

std::optional<Student> StudentRepository::find(int id) {
    pqxx::read_transaction txn{connection_};
    const pqxx::result result = txn.exec(
        "SELECT id, name, surname, department, email FROM " + table_ + " WHERE id = $1",
        pqxx::params{id});
    if (result.empty()) {
        return std::nullopt;
    }
    return to_student(result[0]);
}

void StudentRepository::update(int id, const StudentUpdate& changes) {
    if (changes.empty()) {
        throw std::invalid_argument("nothing to update");
    }

    // Build "SET name = $1, email = $2" only for the fields that were given.
    std::string set_clause;
    pqxx::params params;
    auto add_field = [&](const char* column, const std::optional<std::string>& value) {
        if (value) {
            params.append(*value);
            if (!set_clause.empty()) {
                set_clause += ", ";
            }
            set_clause += std::string(column) + " = $" + std::to_string(params.size());
        }
    };
    add_field("name", changes.name);
    add_field("surname", changes.surname);
    add_field("department", changes.department);
    add_field("email", changes.email);
    params.append(id);
    const std::string id_placeholder = "$" + std::to_string(params.size());

    pqxx::work txn{connection_};
    if (changes.email &&
        !txn.exec("SELECT 1 FROM " + table_ + " WHERE email = $1 AND id <> $2",
                  pqxx::params{*changes.email, id})
             .empty()) {
        throw DuplicateStudent("the e-mail " + *changes.email + " is already used");
    }

    const pqxx::result result =
        txn.exec("UPDATE " + table_ + " SET " + set_clause + " WHERE id = " + id_placeholder, params);
    if (result.affected_rows() == 0) {
        throw StudentNotFound("no student with ID " + std::to_string(id));
    }
    txn.commit();
}

void StudentRepository::remove(int id) {
    pqxx::work txn{connection_};
    const pqxx::result result =
        txn.exec("DELETE FROM " + table_ + " WHERE id = $1", pqxx::params{id});
    if (result.affected_rows() == 0) {
        throw StudentNotFound("no student with ID " + std::to_string(id));
    }
    txn.commit();
}

}  // namespace sis
