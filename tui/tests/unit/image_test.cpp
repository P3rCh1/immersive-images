#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "models/image.hpp"

using namespace models;
using nlohmann::json;

// Helper functions

static json validImageJson() {
    return {
        {"uuid", "123e4567-e89b-12d3-a456-426614174000"},
        {"name", "Test image"},
        {"created_at", "2026-01-01T12:00:00Z"},
        {"seed", 12345},
        {"settings", {
            {"style", "PATCHES"},
            {"palette", "NEON"},
            {"width", 512},
            {"height", 256},
            {"scale", 1.5}
        }}
    };
}

static json validListJson() {
    return {
        {"items", json::array({validImageJson()})},
        {"total", 1},
        {"limit", 50}
    };
}

// CreateImageRequest tests

TEST(CreateImageRequestTest, SerializesRequiredFields) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "Test image";

    json j = request;

    EXPECT_TRUE(j.is_object());
    EXPECT_EQ(j.size(), 2u);
    EXPECT_EQ(j.at("seed"), 12345);
    EXPECT_EQ(j.at("name"), "Test image");
}

TEST(CreateImageRequestTest, OmitsMissingSettings) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "Test image";

    json j = request;

    EXPECT_FALSE(j.contains("settings"));
}

TEST(CreateImageRequestTest, SerializesSettings) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "Test image";

    GenerationSettingsRequest settings;
    settings.style = Geometry::RINGS;
    settings.palette = Palette::OCEAN;
    settings.width = 1024;
    settings.height = 768;
    settings.scale = 2.0;
    settings.additional = Additional::BLUR;

    request.settings = settings;

    json j = request;

    ASSERT_TRUE(j.contains("settings"));
    EXPECT_EQ(j["settings"].size(), 6u);
    EXPECT_EQ(j["settings"]["style"], "RINGS");
    EXPECT_EQ(j["settings"]["palette"], "OCEAN");
    EXPECT_EQ(j["settings"]["width"], 1024);
    EXPECT_EQ(j["settings"]["height"], 768);
    EXPECT_EQ(j["settings"]["scale"], 2.0);
    EXPECT_EQ(j["settings"]["additional"], "BLUR");
}

TEST(CreateImageRequestTest, SerializesEmptySettings) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "Test image";
    request.settings = GenerationSettingsRequest{};

    json j = request;

    ASSERT_TRUE(j.contains("settings"));
    EXPECT_TRUE(j["settings"].is_object());
    EXPECT_TRUE(j["settings"].empty());
}

TEST(CreateImageRequestTest, SerializesPartialSettings) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "Test image";

    GenerationSettingsRequest settings;
    settings.width = 1024;

    request.settings = settings;

    json j = request;

    ASSERT_TRUE(j.contains("settings"));
    EXPECT_EQ(j["settings"].size(), 1u);
    EXPECT_EQ(j["settings"]["width"], 1024);
}

TEST(CreateImageRequestTest, SerializesZeroSeed) {
    CreateImageRequest request;
    request.seed = 0;
    request.name = "Test image";

    json j = request;

    EXPECT_EQ(j.at("seed"), 0);
}

TEST(CreateImageRequestTest, SerializesNegativeSeed) {
    CreateImageRequest request;
    request.seed = -12345;
    request.name = "Test image";

    json j = request;

    EXPECT_EQ(j.at("seed"), -12345);
}

// UpdateImageRequest tests

TEST(UpdateImageRequestTest, SerializesAsObject) {
    UpdateImageRequest request;
    request.name = "Updated image";

    json j = request;

    ASSERT_TRUE(j.is_object());
    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("name"), "Updated image");
}

TEST(UpdateImageRequestTest, SerializesEmptyName) {
    UpdateImageRequest request;
    request.name = "";

    json j = request;

    ASSERT_TRUE(j.is_object());
    EXPECT_EQ(j.at("name"), "");
}

TEST(UpdateImageRequestTest, PreservesSpecialCharacters) {
    UpdateImageRequest request;
    request.name = "Image \"test\" \\ example";

    json j = request;

    ASSERT_TRUE(j.is_object());
    EXPECT_EQ(j.at("name"), request.name);
}

// ImageMeta tests

TEST(ImageMetaTest, DeserializesRequiredFields) {
    json j = validImageJson();

    auto image = j.get<ImageMeta>();

    EXPECT_EQ(
        image.uuid,
        "123e4567-e89b-12d3-a456-426614174000"
    );
    EXPECT_EQ(image.name, "Test image");
    EXPECT_EQ(image.created_at, "2026-01-01T12:00:00Z");
    EXPECT_EQ(image.seed, 12345);
}

TEST(ImageMetaTest, DeserializesNestedSettings) {
    auto image = validImageJson().get<ImageMeta>();

    EXPECT_EQ(image.settings.style, Geometry::PATCHES);
    EXPECT_EQ(image.settings.palette, Palette::NEON);
    EXPECT_EQ(image.settings.width, 512);
    EXPECT_EQ(image.settings.height, 256);
    EXPECT_DOUBLE_EQ(image.settings.scale, 1.5);
    EXPECT_FALSE(image.settings.additional.has_value());
}

TEST(ImageMetaTest, DeserializesAdditionalSetting) {
    json j = validImageJson();
    j["settings"]["additional"] = "PIXEL";

    auto image = j.get<ImageMeta>();

    ASSERT_TRUE(image.settings.additional.has_value());
    EXPECT_EQ(
        image.settings.additional.value(),
        Additional::PIXEL
    );
}

TEST(ImageMetaTest, RejectsMissingUuid) {
    json j = validImageJson();
    j.erase("uuid");

    EXPECT_THROW(j.get<ImageMeta>(), json::out_of_range);
}

TEST(ImageMetaTest, RejectsMissingName) {
    json j = validImageJson();
    j.erase("name");

    EXPECT_THROW(j.get<ImageMeta>(), json::out_of_range);
}

TEST(ImageMetaTest, RejectsMissingCreatedAt) {
    json j = validImageJson();
    j.erase("created_at");

    EXPECT_THROW(j.get<ImageMeta>(), json::out_of_range);
}

TEST(ImageMetaTest, RejectsMissingSeed) {
    json j = validImageJson();
    j.erase("seed");

    EXPECT_THROW(j.get<ImageMeta>(), json::out_of_range);
}

TEST(ImageMetaTest, RejectsMissingSettings) {
    json j = validImageJson();
    j.erase("settings");

    EXPECT_THROW(j.get<ImageMeta>(), json::out_of_range);
}

TEST(ImageMetaTest, RejectsInvalidSeedType) {
    json j = validImageJson();
    j["seed"] = "invalid";

    EXPECT_THROW(j.get<ImageMeta>(), json::type_error);
}

TEST(ImageMetaTest, RejectsInvalidNameType) {
    json j = validImageJson();
    j["name"] = 12345;

    EXPECT_THROW(j.get<ImageMeta>(), json::type_error);
}

// ListImagesResponse tests

TEST(ListImagesResponseTest, DeserializesSingleImage) {
    auto response = validListJson().get<ListImagesResponse>();

    ASSERT_EQ(response.items.size(), 1u);
    EXPECT_EQ(response.items[0].name, "Test image");
    EXPECT_EQ(response.total, 1);
    EXPECT_EQ(response.limit, 50);
}

TEST(ListImagesResponseTest, DeserializesMultipleImages) {
    json j = validListJson();

    json second = validImageJson();
    second["uuid"] = "123e4567-e89b-12d3-a456-426614174001";
    second["name"] = "Second image";

    j["items"].push_back(second);
    j["total"] = 2;

    auto response = j.get<ListImagesResponse>();

    ASSERT_EQ(response.items.size(), 2u);
    EXPECT_EQ(response.items[0].name, "Test image");
    EXPECT_EQ(response.items[1].name, "Second image");
    EXPECT_EQ(response.total, 2);
}

TEST(ListImagesResponseTest, HandlesEmptyList) {
    json j = {
        {"items", json::array()},
        {"total", 0},
        {"limit", 50}
    };

    auto response = j.get<ListImagesResponse>();

    EXPECT_TRUE(response.items.empty());
    EXPECT_EQ(response.total, 0);
    EXPECT_EQ(response.limit, 50);
}

TEST(ListImagesResponseTest, DeserializesNextCursor) {
    json j = validListJson();
    j["next"] = "next-page-cursor";

    auto response = j.get<ListImagesResponse>();

    ASSERT_TRUE(response.next.has_value());
    EXPECT_EQ(response.next.value(), "next-page-cursor");
}

TEST(ListImagesResponseTest, HandlesMissingNextCursor) {
    auto response = validListJson().get<ListImagesResponse>();

    EXPECT_FALSE(response.next.has_value());
}

TEST(ListImagesResponseTest, HandlesNullNextCursor) {
    json j = validListJson();
    j["next"] = nullptr;

    auto response = j.get<ListImagesResponse>();

    EXPECT_FALSE(response.next.has_value());
}

TEST(ListImagesResponseTest, RejectsMissingItems) {
    json j = validListJson();
    j.erase("items");

    EXPECT_THROW(
        j.get<ListImagesResponse>(),
        json::out_of_range
    );
}

TEST(ListImagesResponseTest, RejectsMissingTotal) {
    json j = validListJson();
    j.erase("total");

    EXPECT_THROW(
        j.get<ListImagesResponse>(),
        json::out_of_range
    );
}

TEST(ListImagesResponseTest, RejectsMissingLimit) {
    json j = validListJson();
    j.erase("limit");

    EXPECT_THROW(
        j.get<ListImagesResponse>(),
        json::out_of_range
    );
}

TEST(ListImagesResponseTest, RejectsInvalidItemsType) {
    json j = validListJson();
    j["items"] = "invalid";

    EXPECT_THROW(
        j.get<ListImagesResponse>(),
        json::type_error
    );
}
