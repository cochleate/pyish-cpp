#include "pycpp.h"
#include <gtest/gtest.h>

using namespace pycpp;

TEST(BytesTest, ReprIndexSliceAndHash) {
    Bytes value{65, 10, 255};
    EXPECT_EQ(value.to_string(), "b'A\\n\\xff'");
    EXPECT_EQ(value.__getitem__(Int(0)).to_string(), "65");
    EXPECT_EQ(value.__getitem__(Int(-1)).to_string(), "255");
    EXPECT_EQ(value.__getitem__(slice(1, None)).to_string(), "b'\\n\\xff'");
    EXPECT_TRUE(value.is_true());
    EXPECT_EQ((value + Bytes{66}).to_string(), "b'A\\n\\xffB'");
    EXPECT_EQ(value.hash(), value.hash());
    EXPECT_EQ(value.decode().utf8(), std::string("A\n\xff", 3));
}

TEST(ByteArrayTest, ReprMutationAndUnhashable) {
    ByteArray value{65, 66, 67};
    EXPECT_EQ(value.to_string(), "bytearray(b'ABC')");
    value.__setitem__(Int(1), Int(90));
    EXPECT_EQ(value.to_string(), "bytearray(b'AZC')");
    value.__setitem__(slice(1, 3), Bytes{120, 121});
    EXPECT_EQ(value.to_string(), "bytearray(b'Axy')");
    value.append(Int(122));
    EXPECT_EQ(value.to_string(), "bytearray(b'Axyz')");
    value.insert(Int(1), Int(81));
    EXPECT_EQ(value.to_string(), "bytearray(b'AQxyz')");
    value.extend(Bytes{82, 83});
    EXPECT_EQ(value.to_string(), "bytearray(b'AQxyzRS')");
    EXPECT_EQ(value.pop(Int(-2)).to_string(), "82");
    EXPECT_EQ(value.pop().to_string(), "83");
    EXPECT_EQ(value.decode().utf8(), "AQxyz");
    value.__delitem__(slice(None, None, 2));
    EXPECT_EQ(value.to_string(), "bytearray(b'Qy')");
    EXPECT_THROW((void)value.hash(), TypeError);
}

TEST(BytesBuiltinTest, IterableConstruction) {
    List ints{65, 66, 67};
    EXPECT_EQ(pycpp::bytes(ints).to_string(), "b'ABC'");
    EXPECT_EQ(pycpp::bytearray(ints).to_string(), "bytearray(b'ABC')");
}
