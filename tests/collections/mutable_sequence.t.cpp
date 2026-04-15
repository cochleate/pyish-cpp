#include "pycpp.h"
#include <gtest/gtest.h>
#include <vector>

using namespace pycpp;

namespace {

class DemoMutableSequence : public mutable_sequence<DemoMutableSequence, int> {
public:
    DemoMutableSequence() = default;
    DemoMutableSequence(std::initializer_list<int> init) : values_(init) {}

    std::size_t size() const noexcept {
        return values_.size();
    }

    const int& at(std::size_t index) const {
        return values_.at(index);
    }

    int& at(std::size_t index) {
        return values_.at(index);
    }

    void insert(std::size_t index, const int& value) {
        values_.insert(values_.begin() + index, value);
    }

    void insert(std::size_t index, int&& value) {
        values_.insert(values_.begin() + index, std::move(value));
    }

    void erase(std::size_t index) {
        values_.erase(values_.begin() + index);
    }

    void clear() noexcept {
        values_.clear();
    }

private:
    std::vector<int> values_;
};

} // namespace

TEST(MutableSequenceTest, MutableAccess) {
    DemoMutableSequence seq{1, 2, 3};
    seq[1] = 9;
    EXPECT_EQ(seq[1], 9);
    seq.front() = 4;
    seq.back() = 5;
    EXPECT_EQ(seq.to_vector(), (std::vector<int>{4, 9, 5}));
}

TEST(MutableSequenceTest, AppendInsertAndExtend) {
    DemoMutableSequence seq{1, 3};
    seq.append(4);
    seq.insert(1, 2);
    seq.extend(std::vector<int>{5, 6});
    EXPECT_EQ(seq.to_vector(), (std::vector<int>{1, 2, 3, 4, 5, 6}));
}

TEST(MutableSequenceTest, PopAndRemove) {
    DemoMutableSequence seq{1, 2, 3, 2};
    EXPECT_EQ(seq.pop(), 2);
    EXPECT_EQ(seq.pop(1), 2);
    seq.remove(3);
    EXPECT_EQ(seq.to_vector(), (std::vector<int>{1}));
    EXPECT_EQ(seq.pop(), 1);
    EXPECT_THROW((void)seq.pop(), std::out_of_range);
}

TEST(MutableSequenceTest, ClearAndInheritedQueries) {
    DemoMutableSequence seq{7, 8, 9};
    EXPECT_TRUE(seq.contains(8));
    EXPECT_EQ(seq.count(9), 1u);
    seq.clear();
    EXPECT_TRUE(seq.empty());
    EXPECT_EQ(seq.length(), 0u);
}
