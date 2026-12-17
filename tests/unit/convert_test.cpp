#include <gtest/gtest.h>
#include <utilities/base64.hpp>

// convert byte array to string
std::string BytesToString(const unsigned char* data, size_t len) {
    return std::string(reinterpret_cast<const char*>(data), len);
}

TEST(B64Test, testRoundTrip) {
    const unsigned char test1[] = {0x00};
    const unsigned char test2[] = {0xFF};
    const unsigned char test3[] = {0x00, 0xFF, 0x67, 0x13, 0x37};

    std::string encoded1 = base64_encode(test1, sizeof(test1));
    std::string encoded2 = base64_encode(test2, sizeof(test2));
    std::string encoded3 = base64_encode(test3, sizeof(test3));

    EXPECT_EQ(base64_decode(encoded1), BytesToString(test1, sizeof(test1)));
    EXPECT_EQ(base64_decode(encoded2), BytesToString(test2, sizeof(test2)));
    EXPECT_EQ(base64_decode(encoded3), BytesToString(test3, sizeof(test3)));
}

TEST(B64Test, testVals) {
    const unsigned char test1[] = {}, test2[] = {0x66}, test3[] = {0x66, 0x6F}, 
        test4[] = {0x66, 0x6F, 0x6F}, test5[] = {0x00, 0x00},
        test6[] = {0xFB, 0xEF, 0xBE}, test7[] = {0xFF};
    const unsigned char test_all_b64[48] = {
    0x00, 0x10, 0x83, 0x10, 0x51, 0x87, 0x20, 0x92, 0x8B, 0x30, 0xD3, 0x8F,
    0x41, 0x14, 0x93, 0x51, 0x55, 0x97, 0x61, 0x96, 0x9B, 0x71, 0xD7, 0x9F,
    0x82, 0x18, 0xA3, 0x92, 0x59, 0xA7, 0xA2, 0x9A, 0xAB, 0xB2, 0xDB, 0xAF,
    0xC3, 0x1C, 0xB3, 0xD3, 0x5D, 0xB7, 0xE3, 0x9E, 0xBB, 0xF3, 0xDF, 0xBF
    };
    std::string expected1 = "", expected2 = "Zg==", expected3 = "Zm8=",
        expected4 = "Zm9v", expected5 = "AAA=", expected6 = "++++",
        expected7 = "/w==", 
        full_expected_string = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz0123456789+/";
    EXPECT_EQ(base64_encode(test1, sizeof(test1)), expected1);
    EXPECT_EQ(base64_encode(test2, sizeof(test2)), expected2);
    EXPECT_EQ(base64_encode(test3, sizeof(test3)), expected3);
    EXPECT_EQ(base64_encode(test4, sizeof(test4)), expected4);
    EXPECT_EQ(base64_encode(test5, sizeof(test5)), expected5);
    EXPECT_EQ(base64_encode(test6, sizeof(test6)), expected6);
    EXPECT_EQ(base64_encode(test7, sizeof(test7)), expected7);
    EXPECT_EQ(base64_encode(test_all_b64, 
        sizeof(test_all_b64)), full_expected_string);
}