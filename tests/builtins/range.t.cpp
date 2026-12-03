#include "pyish.h"
#include <gtest/gtest.h>

using namespace pyish;

TEST(RangeTest, ReprTruthinessAndLength) {
    Range simple(5);
    EXPECT_EQ(simple.repr().utf8(), "range(0, 5)");
    EXPECT_TRUE(simple.is_true());
    EXPECT_EQ(len(simple).to_string(), "5");

    Range stepped(1, 6, 2);
    EXPECT_EQ(stepped.repr().utf8(), "range(1, 6, 2)");
}

TEST(RangeTest, IterationAndContainment) {
    auto values = range(1, 6, 2);
    auto it = iter(values);

    EXPECT_EQ(next(it).as<Int>().to_string(), "1");
    EXPECT_EQ(next(it).as<Int>().to_string(), "3");
    EXPECT_EQ(next(it).as<Int>().to_string(), "5");
    EXPECT_THROW((void)next(it), StopIteration);

    EXPECT_TRUE(values.__contains__(Int(3)));
    EXPECT_FALSE(values.__contains__(Int(4)));
}

TEST(RangeTest, EqualityAndHashFollowSequenceSemantics) {
    Range empty_a(0);
    Range empty_b(2, 1, 3);
    Range single_a(0, 1, 9);
    Range single_b(0, 2, 9);
    Range many_a(0, 4, 2);
    Range many_b(0, 3, 2);

    EXPECT_TRUE(empty_a == empty_b);
    EXPECT_TRUE(single_a == single_b);
    EXPECT_TRUE(many_a == many_b);
    EXPECT_EQ(empty_a.hash(), empty_b.hash());
    EXPECT_EQ(single_a.hash(), single_b.hash());
    EXPECT_EQ(many_a.hash(), many_b.hash());
}

TEST(RangeTest, InvalidStepAndOrdering) {
    EXPECT_THROW((void)Range(1, 5, 0), ValueError);
    EXPECT_THROW((void)(Range(5) < Range(5)), TypeError);
}

TEST(RangeTest, ElementsAreIndependentValues) {
    Range values(0, 10);
    EXPECT_FALSE(values.at(0) == values.at(1));
    EXPECT_TRUE(values.at(2) < values.at(5));
    EXPECT_EQ(values[3].to_int64(), 3);
    EXPECT_EQ(values.front().to_int64(), 0);
    EXPECT_EQ(values.back().to_int64(), 9);
}
