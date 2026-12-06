
#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <string>

#include "utils/parse_utils.hpp"

// strict_stoi tests

TEST(ParseUtilsTest, ParsesPositiveInteger) {
    EXPECT_EQ(utils::strict_stoi("512"), 512);
}

TEST(ParseUtilsTest, ParsesNegativeInteger) {
    EXPECT_EQ(utils::strict_stoi("-42"), -42);
}

TEST(ParseUtilsTest, ParsesZeroInteger) {
    EXPECT_EQ(utils::strict_stoi("0"), 0);
}

TEST(ParseUtilsTest, ParsesMaximumInteger) {
    const int value = std::numeric_limits<int>::max();

    EXPECT_EQ(utils::strict_stoi(std::to_string(value)), value);
}

TEST(ParseUtilsTest, ParsesMinimumInteger) {
    const int value = std::numeric_limits<int>::min();

    EXPECT_EQ(utils::strict_stoi(std::to_string(value)), value);
}

TEST(ParseUtilsTest, RejectsEmptyInteger) {
    EXPECT_THROW(utils::strict_stoi(""), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsNonNumericInteger) {
    EXPECT_THROW(utils::strict_stoi("abc"), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsIntegerWithTrailingCharacters) {
    EXPECT_THROW(utils::strict_stoi("123abc"), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsFractionalInteger) {
    EXPECT_THROW(utils::strict_stoi("12.5"), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsIntegerOverflow) {
    EXPECT_THROW(
        utils::strict_stoi("999999999999999999999"),
        std::invalid_argument
    );
}

// strict_stod tests

TEST(ParseUtilsTest, ParsesPositiveDouble) {
    EXPECT_DOUBLE_EQ(utils::strict_stod("1.5"), 1.5);
}

TEST(ParseUtilsTest, ParsesNegativeDouble) {
    EXPECT_DOUBLE_EQ(utils::strict_stod("-2.5"), -2.5);
}

TEST(ParseUtilsTest, ParsesZeroDouble) {
    EXPECT_DOUBLE_EQ(utils::strict_stod("0.0"), 0.0);
}

TEST(ParseUtilsTest, ParsesIntegerAsDouble) {
    EXPECT_DOUBLE_EQ(utils::strict_stod("42"), 42.0);
}

TEST(ParseUtilsTest, ParsesScientificNotation) {
    EXPECT_DOUBLE_EQ(utils::strict_stod("1e3"), 1000.0);
}

TEST(ParseUtilsTest, RejectsEmptyDouble) {
    EXPECT_THROW(utils::strict_stod(""), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsNonNumericDouble) {
    EXPECT_THROW(utils::strict_stod("abc"), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsDoubleWithTrailingCharacters) {
    EXPECT_THROW(utils::strict_stod("12.5abc"), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsMultipleDecimalPoints) {
    EXPECT_THROW(utils::strict_stod("1.2.3"), std::invalid_argument);
}

TEST(ParseUtilsTest, RejectsDoubleOverflow) {
    EXPECT_THROW(utils::strict_stod("1e9999"), std::invalid_argument);
}
