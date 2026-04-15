#include "pycpp/builtins/bool.h"
#include <gtest/gtest.h>

using namespace pycpp;

TEST(BoolTest, DefaultAndFormatting) {
    EXPECT_EQ(Bool().to_string(), "False");
    EXPECT_EQ(Bool(true).to_string(), "True");
    EXPECT_EQ(Bool(false).__repr__(), str("False"));
    EXPECT_EQ(Bool(true).__str__(), str("True"));
}

TEST(BoolTest, ParseFromString) {
    EXPECT_TRUE(Bool("true").value());
    EXPECT_TRUE(Bool(" True ").value());
    EXPECT_TRUE(Bool("1").value());
    EXPECT_FALSE(Bool("false").value());
    EXPECT_FALSE(Bool("0").value());
}

TEST(BoolTest, ParseInvalid) {
    EXPECT_THROW(Bool(""), std::invalid_argument);
    EXPECT_THROW(Bool(" "), std::invalid_argument);
    EXPECT_THROW(Bool("yes"), std::invalid_argument);
}

TEST(BoolTest, EqualityAndOrdering) {
    EXPECT_TRUE(Bool(true) == Bool(true));
    EXPECT_FALSE(Bool(true) == Bool(false));
    EXPECT_TRUE(Bool(false) < Bool(true));
    EXPECT_FALSE(Bool(true) < Bool(false));
    EXPECT_TRUE(Bool(true) >= Bool(true));
}

TEST(BoolTest, TruthinessAndHash) {
    EXPECT_TRUE(Bool(true).__bool__());
    EXPECT_FALSE(Bool(false).__bool__());
    EXPECT_EQ(Bool(true).__hash__(), std::hash<bool>{}(true));
    EXPECT_EQ(Bool(false).__hash__(), std::hash<bool>{}(false));
}

TEST(BoolTest, BooleanOperators) {
    EXPECT_EQ((Bool(true) & Bool(true)).to_string(), "True");
    EXPECT_EQ((Bool(true) & Bool(false)).to_string(), "False");
    EXPECT_EQ((Bool(true) | Bool(false)).to_string(), "True");
    EXPECT_EQ((Bool(true) ^ Bool(true)).to_string(), "False");
    EXPECT_EQ((!Bool(true)).to_string(), "False");
    EXPECT_EQ(Bool(false).__invert__().to_string(), "True");
}
