#include "pycpp.h"
#include <gtest/gtest.h>

using namespace pycpp;

TEST(ListTest, EmptyAndBasicFormatting) {
    List empty;
    EXPECT_EQ(empty.to_string(), "[]");
    EXPECT_FALSE(empty.__bool__());

    List values{Int(1), str("x"), Bool(true)};
    EXPECT_EQ(values.to_string(), "[1, \"x\", True]");
    EXPECT_EQ(values.__repr__(), str("[1, \"x\", True]"));
    EXPECT_EQ(values.__str__(), str("[1, \"x\", True]"));
}

TEST(ListTest, ConvenienceConstructionAndNesting) {
    Tuple nested{1, "x"};
    List values{1, "x", true, 2.5, nested};

    EXPECT_EQ(values.to_string(), "[1, \"x\", True, 2.5, (1, \"x\")]");
    EXPECT_TRUE(values[4].is<Tuple>());
    EXPECT_EQ(values[4].as<Tuple>().to_string(), "(1, \"x\")");
}

TEST(ListTest, MutableSequenceOperations) {
    List values{1, 3};
    values.append(4);
    values.insert(1, 2);
    values.extend(std::vector<AnyObject>{5, 6});

    EXPECT_EQ(values.to_string(), "[1, 2, 3, 4, 5, 6]");

    values[0] = AnyObject("start");
    values.front() = AnyObject(false);
    values.back() = AnyObject(7);

    EXPECT_EQ(values.to_string(), "[False, 2, 3, 4, 5, 7]");
}

TEST(ListTest, PopRemoveAndClear) {
    List values{1, 2, 3, 2};
    EXPECT_EQ(values.pop().as<Int>().to_string(), "2");
    EXPECT_EQ(values.pop(1).as<Int>().to_string(), "2");

    values.remove(AnyObject(3));
    EXPECT_EQ(values.to_string(), "[1]");

    EXPECT_EQ(values.pop().as<Int>().to_string(), "1");
    EXPECT_THROW((void)values.pop(), std::out_of_range);

    values.append("x");
    values.clear();
    EXPECT_TRUE(values.empty());
}

TEST(ListTest, CopyReverseSortAndInsertMatchPythonStyle) {
    List values{3, 1, 2};
    List copied = values.copy();
    copied.sort();
    EXPECT_EQ(values.to_string(), "[3, 1, 2]");
    EXPECT_EQ(copied.to_string(), "[1, 2, 3]");

    values.reverse();
    EXPECT_EQ(values.to_string(), "[2, 1, 3]");

    values.insert(Int(-10), AnyObject(0));
    values.insert(Int(99), AnyObject(4));
    EXPECT_EQ(values.to_string(), "[0, 2, 1, 3, 4]");
    EXPECT_EQ(values.index(AnyObject(3)), 3u);
    EXPECT_EQ(values.count(AnyObject(2)), 1u);
    EXPECT_THROW((void)values.index(AnyObject(9)), ValueError);
}

TEST(ListTest, EqualityOrderingAndConcatenation) {
    List a{1, "a"};
    List b{1, "a"};
    List c{1, "b"};
    List d{1, "a", true};

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a < c);
    EXPECT_TRUE(a < d);

    List joined = a + List{2};
    EXPECT_EQ(joined.to_string(), "[1, \"a\", 2]");
}

TEST(ListTest, GetItemSupportsIndicesAndSlices) {
    List values{0, 1, 2, 3, 4, 5};

    EXPECT_EQ(values.__getitem__(Int(0)).as<Int>().to_string(), "0");
    EXPECT_EQ(values.__getitem__(Int(-1)).as<Int>().to_string(), "5");
    EXPECT_THROW((void)values.__getitem__(Int(6)), IndexError);

    EXPECT_EQ(values.__getitem__(slice(1, 5, 2)).to_string(), "[1, 3]");
    EXPECT_EQ(values.__getitem__(slice(None, None, -1)).to_string(), "[5, 4, 3, 2, 1, 0]");
    EXPECT_EQ(values.__getitem__(slice(4, 1, -2)).to_string(), "[4, 2]");
}

TEST(ListTest, SetItemSupportsIndicesAndSlices) {
    List values{0, 1, 2, 3, 4, 5};

    values.__setitem__(Int(1), AnyObject("x"));
    values.__setitem__(Int(-1), AnyObject(9));
    EXPECT_EQ(values.to_string(), "[0, \"x\", 2, 3, 4, 9]");
    EXPECT_THROW(values.__setitem__(Int(6), AnyObject(0)), IndexError);

    values.__setitem__(slice(1, 4), List{"a", "b"});
    EXPECT_EQ(values.to_string(), "[0, \"a\", \"b\", 4, 9]");

    List extended{0, 1, 2, 3, 4, 5};
    extended.__setitem__(slice(None, None, 2), List{10, 11, 12});
    EXPECT_EQ(extended.to_string(), "[10, 1, 11, 3, 12, 5]");
    EXPECT_THROW(extended.__setitem__(slice(None, None, 2), List{1, 2}), ValueError);
}

TEST(ListTest, DelItemSupportsIndicesAndSlices) {
    List values{0, 1, 2, 3, 4, 5};

    values.__delitem__(Int(1));
    EXPECT_EQ(values.to_string(), "[0, 2, 3, 4, 5]");

    values.__delitem__(slice(1, 4));
    EXPECT_EQ(values.to_string(), "[0, 5]");

    List extended{0, 1, 2, 3, 4, 5};
    extended.__delitem__(slice(None, None, 2));
    EXPECT_EQ(extended.to_string(), "[1, 3, 5]");
    EXPECT_THROW(extended.__delitem__(Int(10)), IndexError);
}

TEST(ListTest, SequenceHelpersAndUnhashable) {
    List values{Int(1), Int(2), Int(2), Int(3)};
    EXPECT_EQ(values.length(), 4u);
    EXPECT_EQ(values.count(AnyObject(Int(2))), 2u);
    EXPECT_EQ(values.index(AnyObject(Int(2))), 1u);
    EXPECT_TRUE(values.contains(AnyObject(Int(3))));
    EXPECT_FALSE(values.contains(AnyObject(Int(9))));
    EXPECT_THROW((void)values.index(AnyObject(Int(9))), ValueError);
    EXPECT_THROW((void)values.hash(), TypeError);
}
