#ifndef SIS_STUDENT_HPP
#define SIS_STUDENT_HPP

#include <optional>
#include <string>

namespace sis {

// One student record.
struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

// Fields to change in an update. Empty optionals are left unchanged.
struct StudentUpdate {
    std::optional<std::string> name;
    std::optional<std::string> surname;
    std::optional<std::string> department;
    std::optional<std::string> email;

    bool empty() const {
        return !name && !surname && !department && !email;
    }
};

}  // namespace sis

#endif  // SIS_STUDENT_HPP
