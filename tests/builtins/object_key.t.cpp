#include "pyish.h"
#include <gtest/gtest.h>

using namespace pyish;

namespace {

struct IdentityKeyObject : object<IdentityKeyObject> {
    int value;
    explicit IdentityKeyObject(int v) : value(v) {}
};

} // namespace

TEST(ObjectKeyTest, HashableBuiltinValuesAreAccepted) {
    ObjectKey int_key(42);
    ObjectKey str_key("name");
    ObjectKey tuple_key(Tuple{1, "x"});

    EXPECT_EQ(int_key.value().as<Int>().to_string(), "42");
    EXPECT_EQ(str_key.value().as<str>().utf8(), "name");
    EXPECT_EQ(tuple_key.value().as<Tuple>().to_string(), "(1, \"x\")");
    EXPECT_EQ(int_key.hash_value(), int_key.hash());
}

TEST(ObjectKeyTest, EqualityAndOrderingUseWrappedObject) {
    ObjectKey a(42);
    ObjectKey b(42);
    ObjectKey c("42");

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_NE(a.hash_value(), 0u);
}

TEST(ObjectKeyTest, UnhashableValuesAreRejected) {
    EXPECT_FALSE(is_hashable(List{1, 2}));
    EXPECT_FALSE(is_hashable(Tuple{1, List{2}}));
    EXPECT_THROW((void)ObjectKey(List{1, 2}), TypeError);
    EXPECT_THROW((void)ObjectKey(Tuple{1, List{2}}), TypeError);
}

TEST(ObjectKeyTest, CustomObjectsFollowObjectHashRules) {
    IdentityKeyObject first(1);
    IdentityKeyObject second(1);

    EXPECT_TRUE(is_hashable(first));

    ObjectKey a(first);
    ObjectKey b(first);
    ObjectKey c(second);

    // Identity-only objects remain identity-based after boxing into AnyObject.
    EXPECT_FALSE(a == b);
    EXPECT_FALSE(a == c);
}
