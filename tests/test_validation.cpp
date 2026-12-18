// Unit tests for input validation (no database needed).

#include <gtest/gtest.h>

#include "validation.hpp"

using sis::ValidationError;

TEST(ParseId, AcceptsPositiveNumbers) {
    EXPECT_EQ(sis::parse_id("1"), 1);
    EXPECT_EQ(sis::parse_id("1001"), 1001);
    EXPECT_EQ(sis::parse_id("999999999"), 999999999);
}

TEST(ParseId, RejectsInvalidValues) {
    EXPECT_THROW(sis::parse_id(""), ValidationError);
    EXPECT_THROW(sis::parse_id("0"), ValidationError);
    EXPECT_THROW(sis::parse_id("-5"), ValidationError);
    EXPECT_THROW(sis::parse_id("12a"), ValidationError);
    EXPECT_THROW(sis::parse_id("1234567890"), ValidationError);  // more than 9 digits
}

TEST(ValidateEmail, AcceptsValidAddresses) {
    EXPECT_NO_THROW(sis::validate_email("ali@school.edu"));
    EXPECT_NO_THROW(sis::validate_email("omer.bezlek@stu.fbu.edu.tr"));
    EXPECT_NO_THROW(sis::validate_email("a_b+tag@mail-server.com"));
}

TEST(ValidateEmail, RejectsInvalidAddresses) {
    EXPECT_THROW(sis::validate_email(""), ValidationError);
    EXPECT_THROW(sis::validate_email("ali.school.edu"), ValidationError);
    EXPECT_THROW(sis::validate_email("ali@school"), ValidationError);
    EXPECT_THROW(sis::validate_email("ali @school.edu"), ValidationError);
    EXPECT_THROW(sis::validate_email("@school.edu"), ValidationError);
}

TEST(ValidateName, AcceptsLettersIncludingTurkish) {
    EXPECT_NO_THROW(sis::validate_name("Name", "Ali"));
    EXPECT_NO_THROW(sis::validate_name("Name", "Ömer Faruk"));
    EXPECT_NO_THROW(sis::validate_name("Surname", "Yılmaz-Çelik"));
}

TEST(ValidateName, RejectsEmptyDigitsAndTooLong) {
    EXPECT_THROW(sis::validate_name("Name", ""), ValidationError);
    EXPECT_THROW(sis::validate_name("Name", "Ali3"), ValidationError);
    EXPECT_THROW(sis::validate_name("Name", "Ali;DROP"), ValidationError);
    EXPECT_THROW(sis::validate_name("Name", std::string(51, 'a')), ValidationError);
}

TEST(ValidateStudent, ChecksEveryField) {
    sis::Student student{1001, "Ali", "Yilmaz", "CSE", "ali@school.edu"};
    EXPECT_NO_THROW(sis::validate_student(student));

    student.department = "C";  // too short
    EXPECT_THROW(sis::validate_student(student), ValidationError);
}
