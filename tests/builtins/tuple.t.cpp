#include "pycpp/builtins/tuple.h"
#include <gtest/gtest.h>

using namespace pycpp;

TEST(TupleTest, EmptyAndBasicFormatting) {
    Tuple empty;
    EXPECT_EQ(empty.to_string(), "()");
    EXPECT_FALSE(empty.__bool__());

    Tuple single{Int(1)};
    EXPECT_EQ(single.to_string(), "(1,)");
    EXPECT_EQ(single.__repr__(), str("(1,)"));
    EXPECT_EQ(single.__str__(), str("(1,)"));
}

TEST(TupleTest, MixedFormattingAndNestedTuple) {
    Tuple nested{Bool(true), str("x")};
    Tuple outer{Int(1), Float(2.5), str("hi"), nested};
    EXPECT_EQ(outer.to_string(), "(1, 2.5, \"hi\", (True, \"x\"))");
}

TEST(TupleTest, ConvenienceConstruction) {
    Tuple values{1, "x", true, 2.5};
    EXPECT_EQ(values.to_string(), "(1, \"x\", True, 2.5)");
}

TEST(TupleTest, SequenceHelpers) {
    Tuple values{Int(1), Int(2), Int(2), Int(3)};
    EXPECT_EQ(values.length(), 4u);
    EXPECT_EQ(values.front().as<Int>().to_string(), "1");
    EXPECT_EQ(values.back().as<Int>().to_string(), "3");
    EXPECT_TRUE(values.contains(AnyObject(Int(2))));
    EXPECT_FALSE(values.contains(AnyObject(Int(9))));
    EXPECT_EQ(values.count(AnyObject(Int(2))), 2u);
    EXPECT_EQ(values.index(AnyObject(Int(2))), 1u);
    EXPECT_THROW((void)values.index(AnyObject(Int(9))), std::out_of_range);
}

TEST(TupleTest, EqualityAndOrdering) {
    Tuple a{Int(1), str("a")};
    Tuple b{Int(1), str("a")};
    Tuple c{Int(1), str("b")};
    Tuple d{Int(1), str("a"), Bool(true)};

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a < c);
    EXPECT_TRUE(a < d);
}

TEST(TupleTest, ConcatenationAndHash) {
    Tuple left{Int(1), Int(2)};
    Tuple right{str("x")};
    Tuple joined = left + right;

    EXPECT_EQ(joined.to_string(), "(1, 2, \"x\")");
    EXPECT_EQ(joined.__hash__(), joined.__hash__());
}

TEST(TupleTest, ReversedAndVector) {
    Tuple values{Bool(false), Bool(true)};
    auto reversed = values.reversed();
    ASSERT_EQ(reversed.size(), 2u);
    EXPECT_EQ(reversed[0].as<Bool>().to_string(), "True");
    EXPECT_EQ(reversed[1].as<Bool>().to_string(), "False");

    auto plain = values.to_vector();
    ASSERT_EQ(plain.size(), 2u);
    EXPECT_EQ(plain[0].as<Bool>().to_string(), "False");
}
