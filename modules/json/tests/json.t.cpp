#include <gtest/gtest.h>

#include "json.h"

#include <cmath>
#include <string>

using namespace pycpp;

TEST(JsonModuleTest, ReturnsModuleName) {
    EXPECT_EQ(pycpp::json::module_name(), "json");
}

TEST(JsonModuleTest, LoadsScalarsAndContainers) {
    AnyObject value = pycpp::json::loads(R"({"name":"rick","count":3,"items":[true,null,2.5]})");

    ASSERT_TRUE(value.is<Dict>());
    const Dict& object = value.as<Dict>();
    EXPECT_EQ(object.at("name").as<str>().utf8(), "rick");
    EXPECT_EQ(object.at("count").as<Int>().to_string(), "3");

    ASSERT_TRUE(object.at("items").is<List>());
    const List& items = object.at("items").as<List>();
    EXPECT_TRUE(items.at(0).as<Bool>().value());
    EXPECT_TRUE(items.at(1).is<NoneType>());
    EXPECT_EQ(items.at(2).as<Float>().to_string(), "2.5");
}

TEST(JsonModuleTest, DumpsRoundTripsJsonTypes) {
    Dict payload{
        {"name", "rick"},
        {"count", 3},
        {"items", List{true, None, 2.5}},
    };

    str encoded = pycpp::json::dumps(AnyObject(payload));
    AnyObject decoded = pycpp::json::loads(encoded);

    ASSERT_TRUE(decoded.is<Dict>());
    EXPECT_TRUE(decoded.as<Dict>() == payload);
}

TEST(JsonModuleTest, DumpsRejectsUnsupportedTypes) {
    EXPECT_THROW((void)pycpp::json::dumps(AnyObject(Set{1, 2})), pycpp::json::JSONError);
    EXPECT_THROW((void)pycpp::json::dumps(AnyObject(Dict{{1, "bad"}})), pycpp::json::JSONError);
}

TEST(JsonModuleTest, LoadsReportsDecodeErrors) {
    EXPECT_THROW((void)pycpp::json::loads("{]"), pycpp::json::JSONDecodeError);
}

TEST(JsonModuleTest, DuplicateKeysKeepFirstPositionAndLastValue) {
    const AnyObject value = pycpp::json::loads(R"({"a":1,"b":2,"a":3})");
    const Dict& dict = value.as<Dict>();
    EXPECT_EQ(dict.size(), 2u);
    EXPECT_EQ(dict.key_at(0).value().as<str>().utf8(), "a");
    EXPECT_EQ(dict.at("a").as<Int>().to_int64(), 3);
    EXPECT_EQ(pycpp::json::dumps(value).utf8(), R"({"a":3,"b":2})");

    // Large objects take the indexed path.
    std::string text = "{";
    for (int i = 0; i < 20; ++i) {
        text += "\"k" + std::to_string(i) + "\":" + std::to_string(i) + ",";
    }
    text += "\"k5\":99}";
    const AnyObject large_value = pycpp::json::loads(text);
    const Dict& large = large_value.as<Dict>();
    EXPECT_EQ(large.size(), 20u);
    EXPECT_EQ(large.at("k5").as<Int>().to_int64(), 99);
}

TEST(JsonModuleTest, BigNumbersAreExactAndRoundTrip) {
    for (const char* text : {"123456789012345678901234567890", "-9223372036854775809",
                             "18446744073709551615", "[4611686018427387904,-4611686018427387905]"}) {
        EXPECT_EQ(pycpp::json::dumps(pycpp::json::loads(text)).utf8(), text);
    }
    EXPECT_EQ(pycpp::json::loads("123456789012345678901234567890").as<Int>().to_string(),
              "123456789012345678901234567890");
    EXPECT_TRUE(std::isinf(pycpp::json::loads("1e400").as<Float>().value()));
    EXPECT_TRUE(std::isinf(pycpp::json::loads("-1e400").as<Float>().value()));
}
