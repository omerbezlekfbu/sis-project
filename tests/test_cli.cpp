// Unit tests for command-line option parsing (no database needed).

#include <gtest/gtest.h>

#include "cli.hpp"

using sis::UsageError;

TEST(ParseOptions, ReadsKeyValuePairs) {
    const auto options =
        sis::parse_options({"--id", "1001", "--name", "Ali"}, {"id", "name", "email"});
    ASSERT_EQ(options.size(), 2u);
    EXPECT_EQ(options.at("id"), "1001");
    EXPECT_EQ(options.at("name"), "Ali");
}

TEST(ParseOptions, RejectsUnknownOption) {
    EXPECT_THROW(sis::parse_options({"--age", "20"}, {"id"}), UsageError);
}

TEST(ParseOptions, RejectsMissingValueAndBadFormat) {
    EXPECT_THROW(sis::parse_options({"--id"}, {"id"}), UsageError);
    EXPECT_THROW(sis::parse_options({"id", "5"}, {"id"}), UsageError);
    EXPECT_THROW(sis::parse_options({"--id", "1", "--id", "2"}, {"id"}), UsageError);
}

TEST(RequireOption, ReturnsValueOrThrows) {
    const sis::Options options{{"id", "7"}};
    EXPECT_EQ(sis::require_option(options, "id"), "7");
    EXPECT_THROW(sis::require_option(options, "email"), UsageError);
}
