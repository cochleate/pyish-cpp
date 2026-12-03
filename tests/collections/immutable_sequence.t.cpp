#include "pyish.h"
#include <gtest/gtest.h>
#include <vector>

using namespace pyish;

namespace {

class DemoImmutableSequence : public immutable_sequence<DemoImmutableSequence, int> {
public:
    DemoImmutableSequence() = default;
    DemoImmutableSequence(std::initializer_list<int> init) : values_(init) {}

    std::size_t size() const noexcept {
        return values_.size();
    }

    const int& at(std::size_t index) const {
        return values_.at(index);
    }

private:
    std::vector<int> values_;
};

} // namespace

TEST(ImmutableSequenceTest, EmptySequence) {
    DemoImmutableSequence seq;
    EXPECT_TRUE(seq.empty());
    EXPECT_EQ(seq.length(), 0u);
    EXPECT_THROW((void)seq.front(), std::out_of_range);
    EXPECT_THROW((void)seq.back(), std::out_of_range);
}

TEST(ImmutableSequenceTest, ElementAccess) {
    DemoImmutableSequence seq{1, 2, 3};
    EXPECT_FALSE(seq.empty());
    EXPECT_EQ(seq.length(), 3u);
    EXPECT_EQ(seq[0], 1);
    EXPECT_EQ(seq.front(), 1);
    EXPECT_EQ(seq.back(), 3);
}

TEST(ImmutableSequenceTest, ContainsAndCount) {
    DemoImmutableSequence seq{1, 2, 2, 3};
    EXPECT_TRUE(seq.contains(2));
    EXPECT_TRUE(seq.__contains__(3));
    EXPECT_FALSE(seq.contains(9));
    EXPECT_EQ(seq.count(2), 2u);
    EXPECT_EQ(seq.count(9), 0u);
}

TEST(ImmutableSequenceTest, IndexLookup) {
    DemoImmutableSequence seq{4, 5, 6, 5};
    EXPECT_EQ(seq.index(4), 0u);
    EXPECT_EQ(seq.index(5), 1u);
    EXPECT_EQ(seq.index(5, 2), 3u);
    EXPECT_THROW((void)seq.index(7), std::out_of_range);
}

TEST(ImmutableSequenceTest, VectorConversions) {
    DemoImmutableSequence seq{7, 8, 9};
    EXPECT_EQ(seq.to_vector(), (std::vector<int>{7, 8, 9}));
    EXPECT_EQ(seq.reversed(), (std::vector<int>{9, 8, 7}));
}
