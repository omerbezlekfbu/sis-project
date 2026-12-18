// Integration tests: they talk to a real PostgreSQL database.
//
// Connection settings come from DB_HOST, DB_PORT, DB_NAME, DB_USER, DB_PASSWORD.
// The tests use their own table ("students_test"), so real data is not touched.
// If no database is reachable the tests are skipped, unless SIS_REQUIRE_DB=1
// (set in CI), in which case they fail.

#include <cstdlib>
#include <memory>

#include <gtest/gtest.h>
#include <pqxx/pqxx>

#include "config.hpp"
#include "student_repository.hpp"

namespace {

class StudentRepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        try {
            conn_ = std::make_unique<pqxx::connection>(
                sis::to_connection_string(sis::load_db_config_from_env()));
        } catch (const pqxx::broken_connection& e) {
            const char* required = std::getenv("SIS_REQUIRE_DB");
            if (required != nullptr && std::string(required) == "1") {
                FAIL() << "Database required but not reachable: " << e.what();
            }
            GTEST_SKIP() << "No database available: " << e.what();
        }
        {
            pqxx::work txn{*conn_};
            txn.exec("DROP TABLE IF EXISTS students_test");
            txn.commit();
        }
        repo_ = std::make_unique<sis::StudentRepository>(*conn_, "students_test");
        repo_->ensure_schema();
    }

    std::unique_ptr<pqxx::connection> conn_;
    std::unique_ptr<sis::StudentRepository> repo_;
};

sis::Student make_student(int id, const std::string& email) {
    return sis::Student{id, "Ali", "Yilmaz", "CSE", email};
}

TEST_F(StudentRepositoryTest, AddAndFindStudent) {
    repo_->add(make_student(1001, "ali@school.edu"));

    const auto found = repo_->find(1001);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "Ali");
    EXPECT_EQ(found->email, "ali@school.edu");
    EXPECT_FALSE(repo_->find(9999).has_value());
}

TEST_F(StudentRepositoryTest, DuplicateIdIsRejectedAndRolledBack) {
    repo_->add(make_student(1001, "ali@school.edu"));

    EXPECT_THROW(repo_->add(make_student(1001, "other@school.edu")), sis::DuplicateStudent);
    EXPECT_THROW(repo_->add(make_student(1002, "ali@school.edu")), sis::DuplicateStudent);
    EXPECT_EQ(repo_->list().size(), 1u);  // nothing extra was saved
}

TEST_F(StudentRepositoryTest, ListIsSortedById) {
    repo_->add(make_student(3, "c@school.edu"));
    repo_->add(make_student(1, "a@school.edu"));
    repo_->add(make_student(2, "b@school.edu"));

    const auto students = repo_->list();
    ASSERT_EQ(students.size(), 3u);
    EXPECT_EQ(students[0].id, 1);
    EXPECT_EQ(students[1].id, 2);
    EXPECT_EQ(students[2].id, 3);
}

TEST_F(StudentRepositoryTest, UpdateChangesOnlyGivenFields) {
    repo_->add(make_student(1001, "ali@school.edu"));

    sis::StudentUpdate changes;
    changes.email = "ali.yilmaz@school.edu";
    repo_->update(1001, changes);

    const auto found = repo_->find(1001);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->email, "ali.yilmaz@school.edu");
    EXPECT_EQ(found->name, "Ali");  // unchanged
}

TEST_F(StudentRepositoryTest, UpdateOrDeleteMissingStudentThrows) {
    sis::StudentUpdate changes;
    changes.name = "Veli";
    EXPECT_THROW(repo_->update(4242, changes), sis::StudentNotFound);
    EXPECT_THROW(repo_->remove(4242), sis::StudentNotFound);
}

TEST_F(StudentRepositoryTest, DeleteRemovesStudent) {
    repo_->add(make_student(1001, "ali@school.edu"));
    repo_->remove(1001);
    EXPECT_FALSE(repo_->find(1001).has_value());
    EXPECT_TRUE(repo_->list().empty());
}

}  // namespace
