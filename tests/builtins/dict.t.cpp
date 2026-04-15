#include "pycpp.h"
#include <gtest/gtest.h>

using namespace pycpp;

TEST(DictTest, EmptyAndBasicFormatting) {
    Dict empty;
    EXPECT_EQ(empty.to_string(), "{}");
    EXPECT_FALSE(empty.__bool__());

    Dict values{{"name", "rick"}, {"age", 42}};
    EXPECT_EQ(values.to_string(), "{\"name\": \"rick\", \"age\": 42}");
    EXPECT_EQ(values.__repr__(), str("{\"name\": \"rick\", \"age\": 42}"));
    EXPECT_EQ(values.__str__(), str("{\"name\": \"rick\", \"age\": 42}"));
}

TEST(DictTest, ConstructionLookupAndContainment) {
    Dict values{{"name", "rick"}, {"age", 42}, {true, "yes"}};

    EXPECT_TRUE(values.contains("name"));
    EXPECT_TRUE(values.__contains__("name"));
    EXPECT_TRUE(values.contains(Bool(true)));
    EXPECT_FALSE(values.contains("missing"));

    EXPECT_EQ(values.at("name").as<str>().utf8(), "rick");
    EXPECT_EQ(values.at("age").as<Int>().to_string(), "42");
    EXPECT_TRUE(values.get("missing").is<NoneType>());
    EXPECT_EQ(values.get("missing", AnyObject("fallback")).as<str>().utf8(), "fallback");
    EXPECT_THROW((void)values.at("missing"), KeyError);
}

TEST(DictTest, SetUpdateEraseAndPop) {
    Dict values{{"name", "rick"}, {"age", 42}};
    values.set("name", "rickard");
    values.set("city", "Boston");

    EXPECT_EQ(values.to_string(), "{\"name\": \"rickard\", \"age\": 42, \"city\": \"Boston\"}");

    EXPECT_TRUE(values.erase("age"));
    EXPECT_FALSE(values.erase("age"));
    EXPECT_EQ(values.pop("city").as<str>().utf8(), "Boston");
    EXPECT_EQ(values.pop("missing", AnyObject("fallback")).as<str>().utf8(), "fallback");
    EXPECT_THROW((void)values.pop("missing"), KeyError);

    Dict updates{{"lang", "cpp"}, {"name", "rick"}};
    values.update(updates);
    EXPECT_EQ(values.to_string(), "{\"name\": \"rick\", \"lang\": \"cpp\"}");

    values.clear();
    EXPECT_TRUE(values.empty());
}

TEST(DictTest, SetDefaultCopyAndFromKeys) {
    Dict values{{"name", "rick"}};

    EXPECT_EQ(values.setdefault("name", AnyObject("other")).as<str>().utf8(), "rick");
    EXPECT_EQ(values.setdefault("lang", AnyObject("cpp")).as<str>().utf8(), "cpp");
    EXPECT_EQ(values.to_string(), "{\"name\": \"rick\", \"lang\": \"cpp\"}");

    Dict copied = values.copy();
    copied.set("lang", "c++");
    EXPECT_EQ(values.at("lang").as<str>().utf8(), "cpp");
    EXPECT_EQ(copied.at("lang").as<str>().utf8(), "c++");

    Dict from_list = Dict::fromkeys(List{"a", "b"}, AnyObject(1));
    EXPECT_EQ(from_list.to_string(), "{\"a\": 1, \"b\": 1}");

    Dict from_tuple = Dict::fromkeys(Tuple{"x", "y"}, AnyObject("v"));
    EXPECT_EQ(from_tuple.to_string(), "{\"x\": \"v\", \"y\": \"v\"}");
}

TEST(DictTest, PopItemUsesLastInsertedOrder) {
    Dict values{{"name", "rick"}, {"age", 42}, {"lang", "cpp"}};

    Tuple item = values.popitem();
    EXPECT_EQ(item.to_string(), "(\"lang\", \"cpp\")");
    EXPECT_EQ(values.to_string(), "{\"name\": \"rick\", \"age\": 42}");

    Dict empty;
    EXPECT_THROW((void)empty.popitem(), KeyError);
}

TEST(DictTest, KeysValuesItemsAndIteration) {
    Dict values{{"name", "rick"}, {"age", 42}};

    auto keys = values.keys();
    auto vals = values.values();
    auto items = values.items();

    EXPECT_EQ(keys.to_string(), "dict_keys([\"name\", \"age\"])");
    EXPECT_EQ(vals.to_string(), "dict_values([\"rick\", 42])");
    EXPECT_EQ(items.to_string(), "dict_items([(\"name\", \"rick\"), (\"age\", 42)])");
    EXPECT_TRUE(keys.contains(AnyObject("name")));
    EXPECT_TRUE(vals.contains(AnyObject(42)));
    EXPECT_TRUE(items.contains(AnyObject(Tuple{"name", "rick"})));
    EXPECT_EQ(len(keys).to_string(), "2");
    EXPECT_EQ(len(vals).to_string(), "2");
    EXPECT_EQ(len(items).to_string(), "2");

    auto it = values.__iter__();
    EXPECT_EQ(it.__next__().as<str>().utf8(), "name");
    EXPECT_EQ(it.__next__().as<str>().utf8(), "age");
    EXPECT_THROW((void)it.__next__(), StopIteration);

    auto key_it = keys.__iter__();
    EXPECT_EQ(key_it.__next__().as<str>().utf8(), "name");

    auto value_it = vals.__iter__();
    EXPECT_EQ(value_it.__next__().as<str>().utf8(), "rick");

    auto item_it = items.__iter__();
    EXPECT_EQ(item_it.__next__().as<Tuple>().to_string(), "(\"name\", \"rick\")");
}

TEST(DictTest, EqualityIgnoresInsertionOrderAndIsUnhashable) {
    Dict left{{"name", "rick"}, {"age", 42}};
    Dict right{{"age", 42}, {"name", "rick"}};
    Dict other{{"name", "rick"}, {"age", 43}};

    EXPECT_TRUE(left == right);
    EXPECT_FALSE(left == other);
    EXPECT_THROW((void)left.hash(), TypeError);
    EXPECT_THROW((void)(left < right), TypeError);
}

TEST(DictTest, UnhashableKeysAreRejected) {
    EXPECT_THROW(((void)Dict{{List{1, 2}, "bad"}}), TypeError);

    Dict values;
    EXPECT_THROW(values.set(List{1, 2}, "bad"), TypeError);
}
