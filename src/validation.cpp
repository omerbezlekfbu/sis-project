#include "validation.hpp"

#include <regex>

namespace sis {

namespace {

constexpr std::size_t kMaxNameLength = 50;
constexpr std::size_t kMaxEmailLength = 100;

bool is_ascii_letter(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_digit(unsigned char c) {
    return c >= '0' && c <= '9';
}

// Bytes >= 0x80 belong to UTF-8 multi-byte characters such as ç, ğ, ı, ö, ş, ü.
bool is_utf8_byte(unsigned char c) {
    return c >= 0x80;
}

}  // namespace

int parse_id(const std::string& text) {
    if (text.empty() || text.size() > 9) {
        throw ValidationError("ID must be a positive number with 1-9 digits (got '" + text + "')");
    }
    for (unsigned char c : text) {
        if (!is_digit(c)) {
            throw ValidationError("ID must contain only digits (got '" + text + "')");
        }
    }
    const int id = std::stoi(text);
    if (id <= 0) {
        throw ValidationError("ID must be greater than 0");
    }
    return id;
}

void validate_name(const std::string& field, const std::string& value) {
    if (value.empty() || value.size() > kMaxNameLength) {
        throw ValidationError(field + " must be 1-50 characters long");
    }
    for (unsigned char c : value) {
        if (!(is_ascii_letter(c) || is_utf8_byte(c) || c == ' ' || c == '-' || c == '\'')) {
            throw ValidationError(field + " may only contain letters, spaces, '-' and ''' (got '" +
                                  value + "')");
        }
    }
}

void validate_department(const std::string& value) {
    if (value.size() < 2 || value.size() > kMaxNameLength) {
        throw ValidationError("Department must be 2-50 characters long");
    }
    for (unsigned char c : value) {
        if (!(is_ascii_letter(c) || is_utf8_byte(c) || is_digit(c) || c == ' ' || c == '-' ||
              c == '&')) {
            throw ValidationError("Department may only contain letters, digits, spaces, '-' and '&'");
        }
    }
}

void validate_email(const std::string& value) {
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}$)");
    if (value.empty() || value.size() > kMaxEmailLength) {
        throw ValidationError("E-mail must be 1-100 characters long");
    }
    if (!std::regex_match(value, pattern)) {
        throw ValidationError("E-mail address is not valid (got '" + value + "')");
    }
}

void validate_student(const Student& student) {
    if (student.id <= 0) {
        throw ValidationError("ID must be greater than 0");
    }
    validate_name("Name", student.name);
    validate_name("Surname", student.surname);
    validate_department(student.department);
    validate_email(student.email);
}

}  // namespace sis
