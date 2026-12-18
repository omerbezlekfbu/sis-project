#ifndef SIS_STUDENT_REPOSITORY_HPP
#define SIS_STUDENT_REPOSITORY_HPP

#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

namespace sis {

// Thrown when no student with the given ID exists.
class StudentNotFound : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Thrown when the ID or e-mail is already used by another student.
class DuplicateStudent : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Database access for students (CRUD).
// Every write runs inside its own transaction: if anything fails before
// commit(), libpqxx rolls the transaction back automatically.
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& connection, std::string table = "students");

    void ensure_schema();
    void add(const Student& student);
    std::vector<Student> list();
    std::optional<Student> find(int id);
    void update(int id, const StudentUpdate& changes);
    void remove(int id);

private:
    pqxx::connection& connection_;
    std::string table_;  // already quoted, safe to put into SQL
};

}  // namespace sis

#endif  // SIS_STUDENT_REPOSITORY_HPP
