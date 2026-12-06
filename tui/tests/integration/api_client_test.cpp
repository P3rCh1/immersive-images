#include <gtest/gtest.h>

#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

#include "api_client.hpp"

using namespace models;
using api::ApiClient;

class ApiClientTest : public ::testing::Test {
protected:
    ApiClient client{getBaseUrl()};
    std::vector<std::string> createdImages;

    static std::string getBaseUrl() {
        const char* url = std::getenv("TEST_API_URL");

        return url
            ? url
            : "http://127.0.0.1:18080";
    }

    void SetUp() override {
        ASSERT_TRUE(client.checkHealth())
            << "Mock server is not available";
    }

    void TearDown() override {
        for (const auto& uuid : createdImages) {
            try {
                client.deleteImage(uuid);
            } catch (const std::exception& e) {
                ADD_FAILURE()
                    << "Failed to clean up image "
                    << uuid << ": " << e.what();
            }
        }
    }

    ImageMeta createTestImage(
        const std::string& name = "Integration test image"
    ) {
        CreateImageRequest request;
        request.seed = 12345;
        request.name = name;

        auto image = client.createImage(request);
        createdImages.push_back(image.uuid);

        return image;
    }
};

// Health check

TEST_F(ApiClientTest, HealthCheckReturnsTrue) {
    EXPECT_TRUE(client.checkHealth());
}

TEST_F(ApiClientTest, HealthCheckReturnsFalseForInvalidPath) {
    ApiClient invalidClient{
        getBaseUrl() + "/invalid"
    };

    EXPECT_FALSE(invalidClient.checkHealth());
}

// Create image

TEST_F(ApiClientTest, CreatesImageWithRequiredFields) {
    auto image = createTestImage();

    EXPECT_FALSE(image.uuid.empty());
    EXPECT_FALSE(image.created_at.empty());
    EXPECT_EQ(image.name, "Integration test image");
    EXPECT_EQ(image.seed, 12345);
}

TEST_F(ApiClientTest, CreatesImageWithDefaultSettings) {
    auto image = createTestImage();

    EXPECT_EQ(image.settings.style, Geometry::PATCHES);
    EXPECT_EQ(image.settings.palette, Palette::NEON);
    EXPECT_EQ(image.settings.width, 512);
    EXPECT_EQ(image.settings.height, 512);
    EXPECT_DOUBLE_EQ(image.settings.scale, 1.0);
    EXPECT_FALSE(image.settings.additional.has_value());
}

TEST_F(ApiClientTest, CreatesImageWithCustomSettings) {
    CreateImageRequest request;
    request.seed = 54321;
    request.name = "Custom settings image";

    GenerationSettingsRequest settings;
    settings.style = Geometry::RINGS;
    settings.palette = Palette::OCEAN;
    settings.additional = Additional::BLUR;
    settings.width = 1024;
    settings.height = 768;
    settings.scale = 2.0;

    request.settings = settings;

    auto image = client.createImage(request);
    createdImages.push_back(image.uuid);

    EXPECT_EQ(image.seed, 54321);
    EXPECT_EQ(image.name, "Custom settings image");
    EXPECT_EQ(image.settings.style, Geometry::RINGS);
    EXPECT_EQ(image.settings.palette, Palette::OCEAN);
    EXPECT_EQ(image.settings.width, 1024);
    EXPECT_EQ(image.settings.height, 768);
    EXPECT_DOUBLE_EQ(image.settings.scale, 2.0);

    ASSERT_TRUE(image.settings.additional.has_value());
    EXPECT_EQ(
        image.settings.additional.value(),
        Additional::BLUR
    );
}

TEST_F(ApiClientTest, RejectsEmptyImageName) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "";

    EXPECT_THROW(
        client.createImage(request),
        std::runtime_error
    );
}

TEST_F(ApiClientTest, RejectsTooLongImageName) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = std::string(256, 'a');

    EXPECT_THROW(
        client.createImage(request),
        std::runtime_error
    );
}

// Get image

TEST_F(ApiClientTest, GetsExistingImage) {
    auto created = createTestImage();

    auto received = client.getImage(created.uuid);

    EXPECT_EQ(received.uuid, created.uuid);
    EXPECT_EQ(received.name, created.name);
    EXPECT_EQ(received.seed, created.seed);
    EXPECT_EQ(received.created_at, created.created_at);
}

TEST_F(ApiClientTest, RejectsUnknownImageUuid) {
    EXPECT_THROW(
        client.getImage(
            "00000000-0000-0000-0000-000000000000"
        ),
        std::runtime_error
    );
}

// List images

TEST_F(ApiClientTest, ListsExistingImages) {
    auto image = createTestImage();

    auto response = client.listImages();

    EXPECT_FALSE(response.items.empty());
    EXPECT_GE(response.total, 1);
    EXPECT_EQ(response.limit, 50);
}

TEST_F(ApiClientTest, RespectsListLimit) {
    createTestImage();
    createTestImage();

    auto response = client.listImages(1);

    EXPECT_EQ(response.items.size(), 1u);
    EXPECT_EQ(response.limit, 1);
    EXPECT_GE(response.total, 2);
}

TEST_F(ApiClientTest, ReturnsPaginationCursor) {
    createTestImage();
    createTestImage();

    auto response = client.listImages(1);

    ASSERT_TRUE(response.next.has_value());
    EXPECT_FALSE(response.next.value().empty());
}

TEST_F(ApiClientTest, RetrievesNextPage) {
    createTestImage();
    createTestImage();

    auto first = client.listImages(1);

    ASSERT_EQ(first.items.size(), 1u);
    ASSERT_TRUE(first.next.has_value());

    auto second = client.listImages(
        1,
        first.next.value()
    );

    ASSERT_EQ(second.items.size(), 1u);

    EXPECT_NE(
        first.items[0].uuid,
        second.items[0].uuid
    );

    EXPECT_EQ(
        second.items[0].uuid,
        first.next.value()
    );
}

// Update image

TEST_F(ApiClientTest, UpdatesImageName) {
    auto image = createTestImage();

    UpdateImageRequest request;
    request.name = "Updated integration image";

    auto updated = client.updateImage(
        image.uuid,
        request
    );

    EXPECT_EQ(updated.uuid, image.uuid);
    EXPECT_EQ(updated.name, request.name);
    EXPECT_EQ(updated.seed, image.seed);
}

TEST_F(ApiClientTest, PersistsUpdatedImageName) {
    auto image = createTestImage();

    UpdateImageRequest request;
    request.name = "Persistent name";

    client.updateImage(image.uuid, request);

    auto received = client.getImage(image.uuid);

    EXPECT_EQ(received.name, request.name);
}

TEST_F(ApiClientTest, RejectsEmptyUpdatedName) {
    auto image = createTestImage();

    UpdateImageRequest request;
    request.name = "";

    EXPECT_THROW(
        client.updateImage(image.uuid, request),
        std::runtime_error
    );
}

TEST_F(ApiClientTest, RejectsUpdateOfUnknownImage) {
    UpdateImageRequest request;
    request.name = "New name";

    EXPECT_THROW(
        client.updateImage(
            "00000000-0000-0000-0000-000000000000",
            request
        ),
        std::runtime_error
    );
}

// Delete image

TEST_F(ApiClientTest, DeletesExistingImage) {
    auto image = createTestImage();

    ASSERT_NO_THROW(client.deleteImage(image.uuid));

    createdImages.pop_back();

    EXPECT_THROW(
        client.getImage(image.uuid),
        std::runtime_error
    );
}

TEST_F(ApiClientTest, RejectsDeletionOfUnknownImage) {
    EXPECT_THROW(
        client.deleteImage(
            "00000000-0000-0000-0000-000000000000"
        ),
        std::runtime_error
    );
}

// Download image

TEST_F(ApiClientTest, DownloadsNonEmptyImage) {
    auto image = createTestImage();

    auto content = client.downloadImage(image.uuid);

    EXPECT_FALSE(content.empty());
}

TEST_F(ApiClientTest, DownloadsPngImage) {
    auto image = createTestImage();

    auto content = client.downloadImage(image.uuid);

    const std::string pngSignature(
        "\x89PNG\r\n\x1a\n", 8
    );

    ASSERT_GE(content.size(), 8u);
    EXPECT_EQ(content.substr(0, 8), pngSignature);
}

TEST_F(ApiClientTest, RejectsDownloadOfUnknownImage) {
    EXPECT_THROW(
        client.downloadImage(
            "00000000-0000-0000-0000-000000000000"
        ),
        std::runtime_error
    );
}

// Error handling

TEST_F(ApiClientTest, ExtractsServerErrorMessage) {
    try {
        client.getImage(
            "00000000-0000-0000-0000-000000000000"
        );

        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& e) {
        EXPECT_STREQ(e.what(), "Image not found");
    }
}

TEST_F(ApiClientTest, ExtractsValidationErrorMessage) {
    CreateImageRequest request;
    request.seed = 12345;
    request.name = "";

    try {
        client.createImage(request);

        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& e) {
        EXPECT_STREQ(e.what(), "name is required");
    }
}
