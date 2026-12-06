#include <gtest/gtest.h>

#include <stdexcept>

#include "models/enums.hpp"

using namespace models;

// Geometry tests

TEST(EnumsTest, StringToGeometry) {
    EXPECT_EQ(strToGeometry("PATCHES"), Geometry::PATCHES);
    EXPECT_EQ(strToGeometry("SPOTS"), Geometry::SPOTS);
    EXPECT_EQ(strToGeometry("RINGS"), Geometry::RINGS);
    EXPECT_EQ(strToGeometry("TERRACES"), Geometry::TERRACES);
    EXPECT_EQ(strToGeometry("WAVES"), Geometry::WAVES);
    EXPECT_EQ(strToGeometry("MOTTLED"), Geometry::MOTTLED);
}

TEST(EnumsTest, GeometryToString) {
    EXPECT_EQ(geometryToStr(Geometry::PATCHES), "PATCHES");
    EXPECT_EQ(geometryToStr(Geometry::SPOTS), "SPOTS");
    EXPECT_EQ(geometryToStr(Geometry::RINGS), "RINGS");
    EXPECT_EQ(geometryToStr(Geometry::TERRACES), "TERRACES");
    EXPECT_EQ(geometryToStr(Geometry::WAVES), "WAVES");
    EXPECT_EQ(geometryToStr(Geometry::MOTTLED), "MOTTLED");
}

TEST(EnumsTest, RejectsUnknownGeometry) {
    EXPECT_THROW(strToGeometry("UNKNOWN"), std::invalid_argument);
}

TEST(EnumsTest, RejectsEmptyGeometry) {
    EXPECT_THROW(strToGeometry(""), std::invalid_argument);
}

TEST(EnumsTest, GeometryIsCaseSensitive) {
    EXPECT_THROW(strToGeometry("patches"), std::invalid_argument);
}

TEST(EnumsTest, GeometryRoundTrip) {
    for (auto value : {
        Geometry::PATCHES,
        Geometry::SPOTS,
        Geometry::RINGS,
        Geometry::TERRACES,
        Geometry::WAVES,
        Geometry::MOTTLED
    }) {
        EXPECT_EQ(strToGeometry(geometryToStr(value)), value);
    }
}

TEST(EnumsTest, InvalidGeometryReturnsEmptyString) {
    EXPECT_EQ(geometryToStr(static_cast<Geometry>(999)), "");
}

// Palette tests

TEST(EnumsTest, StringToPalette) {
    EXPECT_EQ(strToPalette("NEON"), Palette::NEON);
    EXPECT_EQ(strToPalette("DARK"), Palette::DARK);
    EXPECT_EQ(strToPalette("TOXIC"), Palette::TOXIC);
    EXPECT_EQ(strToPalette("RAINBOW"), Palette::RAINBOW);
    EXPECT_EQ(strToPalette("OCEAN"), Palette::OCEAN);
    EXPECT_EQ(strToPalette("LAVA"), Palette::LAVA);
    EXPECT_EQ(strToPalette("MONO"), Palette::MONO);
}

TEST(EnumsTest, PaletteToString) {
    EXPECT_EQ(paletteToStr(Palette::NEON), "NEON");
    EXPECT_EQ(paletteToStr(Palette::DARK), "DARK");
    EXPECT_EQ(paletteToStr(Palette::TOXIC), "TOXIC");
    EXPECT_EQ(paletteToStr(Palette::RAINBOW), "RAINBOW");
    EXPECT_EQ(paletteToStr(Palette::OCEAN), "OCEAN");
    EXPECT_EQ(paletteToStr(Palette::LAVA), "LAVA");
    EXPECT_EQ(paletteToStr(Palette::MONO), "MONO");
}

TEST(EnumsTest, RejectsUnknownPalette) {
    EXPECT_THROW(strToPalette("UNKNOWN"), std::invalid_argument);
}

TEST(EnumsTest, RejectsEmptyPalette) {
    EXPECT_THROW(strToPalette(""), std::invalid_argument);
}

TEST(EnumsTest, PaletteIsCaseSensitive) {
    EXPECT_THROW(strToPalette("neon"), std::invalid_argument);
}

TEST(EnumsTest, PaletteRoundTrip) {
    for (auto value : {
        Palette::NEON,
        Palette::DARK,
        Palette::TOXIC,
        Palette::RAINBOW,
        Palette::OCEAN,
        Palette::LAVA,
        Palette::MONO
    }) {
        EXPECT_EQ(strToPalette(paletteToStr(value)), value);
    }
}

TEST(EnumsTest, InvalidPaletteReturnsEmptyString) {
    EXPECT_EQ(paletteToStr(static_cast<Palette>(999)), "");
}

// Additional tests

TEST(EnumsTest, StringToAdditional) {
    EXPECT_EQ(strToAdditional("PIXEL"), Additional::PIXEL);
    EXPECT_EQ(strToAdditional("BLUR"), Additional::BLUR);
}

TEST(EnumsTest, AdditionalToString) {
    EXPECT_EQ(additionalToStr(Additional::PIXEL), "PIXEL");
    EXPECT_EQ(additionalToStr(Additional::BLUR), "BLUR");
}

TEST(EnumsTest, RejectsUnknownAdditional) {
    EXPECT_THROW(strToAdditional("UNKNOWN"), std::invalid_argument);
}

TEST(EnumsTest, RejectsEmptyAdditional) {
    EXPECT_THROW(strToAdditional(""), std::invalid_argument);
}

TEST(EnumsTest, AdditionalIsCaseSensitive) {
    EXPECT_THROW(strToAdditional("pixel"), std::invalid_argument);
}

TEST(EnumsTest, AdditionalRoundTrip) {
    for (auto value : {
        Additional::PIXEL,
        Additional::BLUR
    }) {
        EXPECT_EQ(strToAdditional(additionalToStr(value)), value);
    }
}

TEST(EnumsTest, InvalidAdditionalReturnsEmptyString) {
    EXPECT_EQ(additionalToStr(static_cast<Additional>(999)), "");
}
