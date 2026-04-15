#include "pycpp.h"
#include <gtest/gtest.h>

using namespace pycpp;

TEST(SliceTest, ReprEqualityAndTruthiness) {
    auto value = slice(1, 5, 2);
    EXPECT_EQ(value.repr().utf8(), "slice(1, 5, 2)");
    EXPECT_TRUE(value.is_true());
    EXPECT_TRUE(value == slice(1, 5, 2));
    EXPECT_FALSE(value == slice(1, 5, None));
}

TEST(SliceTest, HandlesNoneAndIndices) {
    auto value = slice(None, 5, None);
    EXPECT_EQ(value.repr().utf8(), "slice(None, 5, None)");

    const auto [start, stop, step] = value.indices(10);
    EXPECT_EQ(start, 0);
    EXPECT_EQ(stop, 5);
    EXPECT_EQ(step, 1);

    const auto [rev_start, rev_stop, rev_step] = slice(None, None, -1).indices(6);
    EXPECT_EQ(rev_start, 5);
    EXPECT_EQ(rev_stop, -1);
    EXPECT_EQ(rev_step, -1);
}

TEST(SliceTest, UnhashableAndInvalidStep) {
    EXPECT_THROW((void)slice(1, 5, 0), ValueError);
    EXPECT_THROW((void)slice(1, 5, 2).hash(), TypeError);
    EXPECT_THROW((void)(slice(1, 5, 2) < slice(1, 5, 2)), TypeError);
}
