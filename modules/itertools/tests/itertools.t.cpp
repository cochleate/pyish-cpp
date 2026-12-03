#include <gtest/gtest.h>

#include "pyish.h"
#include "itertools.h"

using namespace pyish;

TEST(ItertoolsTest, CountYieldsArithmeticProgression) {
    auto it = itertools::count(3, 2);
    EXPECT_EQ(next(it).as<Int>().to_string(), "3");
    EXPECT_EQ(next(it).as<Int>().to_string(), "5");
    EXPECT_EQ(next(it).as<Int>().to_string(), "7");
}

TEST(ItertoolsTest, RepeatFiniteAndInfinite) {
    auto finite = itertools::repeat("x", 2);
    EXPECT_EQ(next(finite).as<str>().utf8(), "x");
    EXPECT_EQ(next(finite).as<str>().utf8(), "x");
    EXPECT_THROW((void)next(finite), StopIteration);

    auto infinite = itertools::repeat(Bool(true));
    EXPECT_EQ(next(infinite).as<Bool>().to_string(), "True");
    EXPECT_EQ(next(infinite).as<Bool>().to_string(), "True");
}

TEST(ItertoolsTest, ChainCombinesIterables) {
    List values{1, 2};
    Tuple more{"x"};
    auto chained = itertools::chain(values, more, str("ab"));

    EXPECT_EQ(next(chained).as<Int>().to_string(), "1");
    EXPECT_EQ(next(chained).as<Int>().to_string(), "2");
    EXPECT_EQ(next(chained).as<str>().utf8(), "x");
    EXPECT_EQ(next(chained).as<str>().utf8(), "a");
    EXPECT_EQ(next(chained).as<str>().utf8(), "b");
    EXPECT_THROW((void)next(chained), StopIteration);
}

TEST(ItertoolsTest, ISliceSkipsAndSteps) {
    List values{0, 1, 2, 3, 4, 5};
    auto sliced = itertools::islice(values, 1, 6, 2);

    EXPECT_EQ(next(sliced).as<Int>().to_string(), "1");
    EXPECT_EQ(next(sliced).as<Int>().to_string(), "3");
    EXPECT_EQ(next(sliced).as<Int>().to_string(), "5");
    EXPECT_THROW((void)next(sliced), StopIteration);

    EXPECT_THROW((void)itertools::islice(values, 0, 3, 0), ValueError);
}

TEST(ItertoolsTest, EnumerateProducesTuplePairs) {
    List values{"a", "b"};
    auto enumerated = itertools::enumerate(values, Int(4));

    const auto first = next(enumerated).as<Tuple>();
    EXPECT_EQ(first.at(0).as<Int>().to_string(), "4");
    EXPECT_EQ(first.at(1).as<str>().utf8(), "a");

    const auto second = next(enumerated).as<Tuple>();
    EXPECT_EQ(second.at(0).as<Int>().to_string(), "5");
    EXPECT_EQ(second.at(1).as<str>().utf8(), "b");

    EXPECT_THROW((void)next(enumerated), StopIteration);
}

TEST(ItertoolsTest, CycleRepeatsCachedValues) {
    auto cycled = itertools::cycle(List{1, 2});

    EXPECT_EQ(next(cycled).as<Int>().to_string(), "1");
    EXPECT_EQ(next(cycled).as<Int>().to_string(), "2");
    EXPECT_EQ(next(cycled).as<Int>().to_string(), "1");
    EXPECT_EQ(next(cycled).as<Int>().to_string(), "2");

    auto empty_cycle = itertools::cycle(List{});
    EXPECT_THROW((void)next(empty_cycle), StopIteration);
}

TEST(ItertoolsTest, AccumulateBuildsRunningTotals) {
    auto ints = itertools::accumulate(List{1, 2, 3});
    EXPECT_EQ(next(ints).as<Int>().to_string(), "1");
    EXPECT_EQ(next(ints).as<Int>().to_string(), "3");
    EXPECT_EQ(next(ints).as<Int>().to_string(), "6");
    EXPECT_THROW((void)next(ints), StopIteration);

    auto words = itertools::accumulate(List{"a", "b", "c"});
    EXPECT_EQ(next(words).as<str>().utf8(), "a");
    EXPECT_EQ(next(words).as<str>().utf8(), "ab");
    EXPECT_EQ(next(words).as<str>().utf8(), "abc");
}

TEST(ItertoolsTest, CompressFiltersBySelectors) {
    auto filtered = itertools::compress(List{"a", "b", "c", "d"}, List{0, 1, false, true});
    EXPECT_EQ(next(filtered).as<str>().utf8(), "b");
    EXPECT_EQ(next(filtered).as<str>().utf8(), "d");
    EXPECT_THROW((void)next(filtered), StopIteration);
}

TEST(ItertoolsTest, ZipLongestPadsShorterIterables) {
    auto zipped = itertools::zip_longest(List{1, 2}, str("a"));

    const auto first = next(zipped).as<Tuple>();
    EXPECT_EQ(first.at(0).as<Int>().to_string(), "1");
    EXPECT_EQ(first.at(1).as<str>().utf8(), "a");

    const auto second = next(zipped).as<Tuple>();
    EXPECT_EQ(second.at(0).as<Int>().to_string(), "2");
    EXPECT_TRUE(second.at(1).is<NoneType>());

    EXPECT_THROW((void)next(zipped), StopIteration);

    auto custom_fill = itertools::zip_longest_with(AnyObject(str("?")), List{1}, List{2, 3});
    const auto custom_second = next(custom_fill).as<Tuple>();
    EXPECT_EQ(custom_second.at(0).as<Int>().to_string(), "1");
    EXPECT_EQ(custom_second.at(1).as<Int>().to_string(), "2");
    const auto custom_third = next(custom_fill).as<Tuple>();
    EXPECT_EQ(custom_third.at(0).as<str>().utf8(), "?");
    EXPECT_EQ(custom_third.at(1).as<Int>().to_string(), "3");
    EXPECT_THROW((void)next(custom_fill), StopIteration);
}
