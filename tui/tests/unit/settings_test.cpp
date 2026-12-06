#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <stdexcept>

#include "models/settings.hpp"

using namespace models;
using nlohmann::json;

// Helper function

static json validSettingsJson() {
    return {
        {"style", "PATCHES"},
        {"palette", "NEON"},
        {"width", 512},
        {"height", 256},
        {"scale", 1.5}
    };
}

// GenerationSettingsRequest tests

TEST(SettingsRequestTest, EmptyRequestProducesEmptyObject) {
    GenerationSettingsRequest request;

    json j = request;

    EXPECT_TRUE(j.is_object());
    EXPECT_TRUE(j.empty());
}

TEST(SettingsRequestTest, SerializesAllFields) {
    GenerationSettingsRequest request;

    request.style = Geometry::PATCHES;
    request.palette = Palette::NEON;
    request.additional = Additional::BLUR;
    request.width = 512;
    request.height = 256;
    request.scale = 1.5;

    json j = request;

    EXPECT_EQ(j.size(), 6u);
    EXPECT_EQ(j.at("style"), "PATCHES");
    EXPECT_EQ(j.at("palette"), "NEON");
    EXPECT_EQ(j.at("additional"), "BLUR");
    EXPECT_EQ(j.at("width"), 512);
    EXPECT_EQ(j.at("height"), 256);
    EXPECT_EQ(j.at("scale"), 1.5);
}

TEST(SettingsRequestTest, SerializesStyleOnly) {
    GenerationSettingsRequest request;
    request.style = Geometry::RINGS;

    json j = request;

    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("style"), "RINGS");
}

TEST(SettingsRequestTest, SerializesPaletteOnly) {
    GenerationSettingsRequest request;
    request.palette = Palette::OCEAN;

    json j = request;

    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("palette"), "OCEAN");
}

TEST(SettingsRequestTest, SerializesAdditionalOnly) {
    GenerationSettingsRequest request;
    request.additional = Additional::PIXEL;

    json j = request;

    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("additional"), "PIXEL");
}

TEST(SettingsRequestTest, SerializesWidthOnly) {
    GenerationSettingsRequest request;
    request.width = 1024;

    json j = request;

    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("width"), 1024);
}

TEST(SettingsRequestTest, SerializesHeightOnly) {
    GenerationSettingsRequest request;
    request.height = 768;

    json j = request;

    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("height"), 768);
}

TEST(SettingsRequestTest, SerializesScaleOnly) {
    GenerationSettingsRequest request;
    request.scale = 2.5;

    json j = request;

    EXPECT_EQ(j.size(), 1u);
    EXPECT_EQ(j.at("scale"), 2.5);
}

TEST(SettingsRequestTest, OmitsUnsetFields) {
    GenerationSettingsRequest request;

    request.width = 512;
    request.height = 512;

    json j = request;

    EXPECT_EQ(j.size(), 2u);
    EXPECT_FALSE(j.contains("style"));
    EXPECT_FALSE(j.contains("palette"));
    EXPECT_FALSE(j.contains("additional"));
    EXPECT_FALSE(j.contains("scale"));
}

TEST(SettingsRequestTest, SerializesExplicitZeroValues) {
    GenerationSettingsRequest request;

    request.width = 0;
    request.height = 0;
    request.scale = 0.0;

    json j = request;

    EXPECT_EQ(j.size(), 3u);
    EXPECT_EQ(j.at("width"), 0);
    EXPECT_EQ(j.at("height"), 0);
    EXPECT_EQ(j.at("scale"), 0.0);
}

// GenerationSettingsResponse tests

TEST(SettingsResponseTest, DeserializesRequiredFields) {
    json j = validSettingsJson();

    auto response = j.get<GenerationSettingsResponse>();

    EXPECT_EQ(response.style, Geometry::PATCHES);
    EXPECT_EQ(response.palette, Palette::NEON);
    EXPECT_EQ(response.width, 512);
    EXPECT_EQ(response.height, 256);
    EXPECT_DOUBLE_EQ(response.scale, 1.5);
}

TEST(SettingsResponseTest, DeserializesAdditionalField) {
    json j = validSettingsJson();
    j["additional"] = "BLUR";

    auto response = j.get<GenerationSettingsResponse>();

    ASSERT_TRUE(response.additional.has_value());
    EXPECT_EQ(response.additional.value(), Additional::BLUR);
}

TEST(SettingsResponseTest, HandlesMissingAdditional) {
    json j = validSettingsJson();

    auto response = j.get<GenerationSettingsResponse>();

    EXPECT_FALSE(response.additional.has_value());
}

TEST(SettingsResponseTest, HandlesNullAdditional) {
    json j = validSettingsJson();
    j["additional"] = nullptr;

    auto response = j.get<GenerationSettingsResponse>();

    EXPECT_FALSE(response.additional.has_value());
}

TEST(SettingsResponseTest, RejectsMissingStyle) {
    json j = validSettingsJson();
    j.erase("style");

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::out_of_range
    );
}

TEST(SettingsResponseTest, RejectsMissingPalette) {
    json j = validSettingsJson();
    j.erase("palette");

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::out_of_range
    );
}

TEST(SettingsResponseTest, RejectsMissingWidth) {
    json j = validSettingsJson();
    j.erase("width");

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::out_of_range
    );
}

TEST(SettingsResponseTest, RejectsMissingHeight) {
    json j = validSettingsJson();
    j.erase("height");

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::out_of_range
    );
}

TEST(SettingsResponseTest, RejectsMissingScale) {
    json j = validSettingsJson();
    j.erase("scale");

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::out_of_range
    );
}

TEST(SettingsResponseTest, RejectsUnknownStyle) {
    json j = validSettingsJson();
    j["style"] = "UNKNOWN";

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        std::invalid_argument
    );
}

TEST(SettingsResponseTest, RejectsUnknownPalette) {
    json j = validSettingsJson();
    j["palette"] = "UNKNOWN";

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        std::invalid_argument
    );
}

TEST(SettingsResponseTest, RejectsUnknownAdditional) {
    json j = validSettingsJson();
    j["additional"] = "UNKNOWN";

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        std::invalid_argument
    );
}

TEST(SettingsResponseTest, RejectsInvalidWidthType) {
    json j = validSettingsJson();
    j["width"] = "512";

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::type_error
    );
}

TEST(SettingsResponseTest, RejectsInvalidHeightType) {
    json j = validSettingsJson();
    j["height"] = "256";

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::type_error
    );
}

TEST(SettingsResponseTest, RejectsInvalidScaleType) {
    json j = validSettingsJson();
    j["scale"] = "1.5";

    EXPECT_THROW(
        j.get<GenerationSettingsResponse>(),
        json::type_error
    );
}

TEST(SettingsResponseTest, IgnoresUnknownFields) {
    json j = validSettingsJson();
    j["unknown_field"] = "test";

    auto response = j.get<GenerationSettingsResponse>();

    EXPECT_EQ(response.style, Geometry::PATCHES);
    EXPECT_EQ(response.width, 512);
    EXPECT_DOUBLE_EQ(response.scale, 1.5);
}
