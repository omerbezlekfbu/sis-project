#ifndef SIS_VALIDATION_HPP
#define SIS_VALIDATION_HPP

#include <stdexcept>
#include <string>

#include "student.hpp"

namespace sis {

// Thrown when user input is not valid.
class ValidationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Parses a student ID: a positive whole number with at most 9 digits.
int parse_id(const std::string& text);

// Name and surname: 1-50 characters, letters (also Turkish letters),
// spaces, hyphens and apostrophes. "field" is used in error messages.
void validate_name(const std::string& field, const std::string& value);

// Department: 2-50 characters, letters, digits, spaces, '&' and '-'.
void validate_department(const std::string& value);

// E-mail: simple format check (user@domain.tld), at most 100 characters.
void validate_email(const std::string& value);

// Validates every field of a student.
void validate_student(const Student& student);

}  // namespace sis

#endif  // SIS_VALIDATION_HPP
