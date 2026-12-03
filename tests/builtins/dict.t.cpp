#include "pycpp.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <cstdint>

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
    EXPECT_EQ(values.get("missing", "fallback").as<str>().utf8(), "fallback");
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
    EXPECT_EQ(values.pop("missing", "fallback").as<str>().utf8(), "fallback");
    EXPECT_THROW((void)values.pop("missing"), KeyError);

    Dict updates{{"lang", "cpp"}, {"name", "rick"}};
    values.update(updates);
    EXPECT_EQ(values.to_string(), "{\"name\": \"rick\", \"lang\": \"cpp\"}");

    values.clear();
    EXPECT_TRUE(values.empty());
}

TEST(DictTest, SetDefaultCopyAndFromKeys) {
    Dict values{{"name", "rick"}};

    EXPECT_EQ(values.setdefault("name", "other").as<str>().utf8(), "rick");
    EXPECT_EQ(values.setdefault("lang", "cpp").as<str>().utf8(), "cpp");
    EXPECT_EQ(values.to_string(), "{\"name\": \"rick\", \"lang\": \"cpp\"}");

    Dict copied = values.copy();
    copied.set("lang", "c++");
    EXPECT_EQ(values.at("lang").as<str>().utf8(), "cpp");
    EXPECT_EQ(copied.at("lang").as<str>().utf8(), "c++");

    Dict from_list = Dict::fromkeys(List{"a", "b"}, 1);
    EXPECT_EQ(from_list.to_string(), "{\"a\": 1, \"b\": 1}");

    Dict from_tuple = Dict::fromkeys(Tuple{"x", "y"}, "v");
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
    EXPECT_TRUE(keys.contains("name"));
    EXPECT_TRUE(vals.contains(42));
    EXPECT_TRUE(items.contains(Tuple{"name", "rick"}));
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

namespace {

// Reference model: insertion-ordered list of (key, value) pairs with linear lookup.
using RefDict = std::vector<std::pair<long long, long long>>;

void expect_matches(const Dict& dict, const RefDict& ref) {
    ASSERT_EQ(dict.size(), ref.size());
    for (std::size_t i = 0; i < ref.size(); ++i) {
        EXPECT_EQ(dict.key_at(i).value().as<Int>().to_int64(), ref[i].first);
        EXPECT_EQ(dict.value_at(i).as<Int>().to_int64(), ref[i].second);
        EXPECT_EQ(dict.at(ref[i].first).as<Int>().to_int64(), ref[i].second);
    }
}

} // namespace

TEST(DictTest, RandomOperationsMatchReferenceAcrossIndexSizes) {
    // Keys repeat (small key space) and are multiples of 4096 so their hashes share low
    // bits and probe sequences overlap, exercising O(1) removal of the last entry. Dicts grow and
    // shrink across the point where the hash table is built and dropped.
    std::uint64_t state = 0x9E3779B97F4A7C15ULL;
    auto next = [&](std::uint64_t bound) {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return static_cast<long long>(state % bound);
    };

    for (int round = 0; round < 20; ++round) {
        Dict dict;
        RefDict ref;
        const long long key_space = 4 + round * 8;
        for (int step = 0; step < 600; ++step) {
            const long long key = next(key_space) * 4096;
            auto it = std::find_if(ref.begin(), ref.end(), [&](const auto& kv) { return kv.first == key; });
            switch (next(7)) {
                case 0:
                case 1:
                case 5: {
                    const long long value = next(1000);
                    dict.set(key, value);
                    if (it != ref.end()) {
                        it->second = value;
                    } else {
                        ref.emplace_back(key, value);
                    }
                    break;
                }
                case 2: {
                    EXPECT_EQ(dict.erase(key), it != ref.end());
                    if (it != ref.end()) {
                        ref.erase(it);
                    }
                    break;
                }
                case 3: {
                    if (ref.empty()) {
                        EXPECT_THROW(dict.popitem(), KeyError);
                    } else {
                        Tuple item = dict.popitem();
                        EXPECT_EQ(item.at(0).as<Int>().to_int64(), ref.back().first);
                        EXPECT_EQ(item.at(1).as<Int>().to_int64(), ref.back().second);
                        ref.pop_back();
                    }
                    break;
                }
                case 4: {
                    const AnyObject popped = dict.pop(key, -1);
                    EXPECT_EQ(popped.as<Int>().to_int64(), it != ref.end() ? it->second : -1);
                    if (it != ref.end()) {
                        ref.erase(it);
                    }
                    break;
                }
                default:
                    EXPECT_EQ(dict.contains(key), it != ref.end());
                    break;
            }
        }
        expect_matches(dict, ref);
        expect_matches(dict.copy(), ref);
    }
}

TEST(DictTest, LazyIndexBuildsOnFirstLookup) {
    std::vector<Dict::storage_item> entries;
    for (int i = 0; i < 100; ++i) {
        entries.emplace_back(ObjectKey(str("k" + std::to_string(i))), AnyObject(i));
    }
    Dict dict(std::move(entries), Dict::IndexMode::Lazy);
    EXPECT_EQ(dict.size(), 100u);
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(dict.at(str("k" + std::to_string(i))).as<Int>().to_int64(), i);
    }
    EXPECT_FALSE(dict.contains("k100"));
    dict.set("k100", 100);
    EXPECT_EQ(dict.at("k100").as<Int>().to_int64(), 100);
}
