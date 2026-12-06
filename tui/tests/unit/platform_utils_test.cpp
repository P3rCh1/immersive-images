#include <gtest/gtest.h>

#include "utils/platform_utils.hpp"

TEST(PlatformUtilsTest, PreservesValidFileName) {
    EXPECT_EQ(utils::sanitizeFileName("image"), "image");
}

TEST(PlatformUtilsTest, PreservesLettersAndDigits) {
    EXPECT_EQ(utils::sanitizeFileName("Image123"), "Image123");
}

TEST(PlatformUtilsTest, PreservesHyphensAndUnderscores) {
    EXPECT_EQ(
        utils::sanitizeFileName("my-image_01"),
        "my-image_01"
    );
}

TEST(PlatformUtilsTest, RemovesSpaces) {
    EXPECT_EQ(utils::sanitizeFileName("my image"), "myimage");
}

TEST(PlatformUtilsTest, RemovesDots) {
    EXPECT_EQ(utils::sanitizeFileName("image.png"), "imagepng");
}

TEST(PlatformUtilsTest, RemovesSpecialCharacters) {
    EXPECT_EQ(utils::sanitizeFileName("a@b#c!"), "abc");
}

TEST(PlatformUtilsTest, RemovesPathSeparators) {
    EXPECT_EQ(
        utils::sanitizeFileName("folder/image"),
        "folderimage"
    );

    EXPECT_EQ(
        utils::sanitizeFileName("folder\\image"),
        "folderimage"
    );
}

TEST(PlatformUtilsTest, RemovesParentDirectoryReferences) {
    EXPECT_EQ(utils::sanitizeFileName("../image"), "image");
}

TEST(PlatformUtilsTest, EmptyInputReturnsDefaultName) {
    EXPECT_EQ(utils::sanitizeFileName(""), "image");
}

TEST(PlatformUtilsTest, InvalidCharactersReturnDefaultName) {
    EXPECT_EQ(utils::sanitizeFileName("!@#$%"), "image");
}

TEST(PlatformUtilsTest, WhitespaceReturnsDefaultName) {
    EXPECT_EQ(utils::sanitizeFileName("   "), "image");
    EXPECT_EQ(utils::sanitizeFileName("\t\n\r"), "image");
}

TEST(PlatformUtilsTest, PreservesNumericFileName) {
    EXPECT_EQ(utils::sanitizeFileName("12345"), "12345");
}
