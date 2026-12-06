#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <string>

#include "models/error.hpp"

using namespace models;
using nlohmann::json;

// Helper function

static json makeErrorJson(const std::string& message) {
    return {
        {"error", {
            {"message", message}
        }}
    };
}

// ApiError tests

TEST(ApiErrorTest, DeserializesErrorMessage) {
    json j = makeErrorJson("Image not found");

    auto error = j.get<ApiError>();

    EXPECT_EQ(error.message, "Image not found");
}

TEST(ApiErrorTest, HandlesEmptyMessage) {
    json j = makeErrorJson("");

    auto error = j.get<ApiError>();

    EXPECT_TRUE(error.message.empty());
}

TEST(ApiErrorTest, PreservesRussianMessage) {
    json j = makeErrorJson("Изображение не найдено");

    auto error = j.get<ApiError>();

    EXPECT_EQ(error.message, "Изображение не найдено");
}

TEST(ApiErrorTest, PreservesSpecialCharacters) {
    const std::string message =
        "Invalid \"name\"\nPath: folder\\image";

    json j = makeErrorJson(message);

    auto error = j.get<ApiError>();

    EXPECT_EQ(error.message, message);
}

TEST(ApiErrorTest, PreservesLongMessage) {
    const std::string message(10000, 'a');

    json j = makeErrorJson(message);

    auto error = j.get<ApiError>();

    EXPECT_EQ(error.message.size(), 10000u);
    EXPECT_EQ(error.message, message);
}

TEST(ApiErrorTest, IgnoresAdditionalFields) {
    json j = makeErrorJson("Image not found");

    j["status"] = 404;
    j["error"]["code"] = "NOT_FOUND";

    auto error = j.get<ApiError>();

    EXPECT_EQ(error.message, "Image not found");
}

TEST(ApiErrorTest, RejectsMissingErrorField) {
    json j = {
        {"message", "Image not found"}
    };

    EXPECT_THROW(
        j.get<ApiError>(),
        json::out_of_range
    );
}

TEST(ApiErrorTest, RejectsMissingMessageField) {
    json j = {
        {"error", json::object()}
    };

    EXPECT_THROW(
        j.get<ApiError>(),
        json::out_of_range
    );
}

TEST(ApiErrorTest, RejectsNumericMessage) {
    json j = {
        {"error", {
            {"message", 404}
        }}
    };

    EXPECT_THROW(
        j.get<ApiError>(),
        json::type_error
    );
}

TEST(ApiErrorTest, RejectsNullMessage) {
    json j = {
        {"error", {
            {"message", nullptr}
        }}
    };

    EXPECT_THROW(
        j.get<ApiError>(),
        json::type_error
    );
}

TEST(ApiErrorTest, RejectsInvalidErrorType) {
    json j = {
        {"error", "Image not found"}
    };

    EXPECT_THROW(
        j.get<ApiError>(),
        json::type_error
    );
}

TEST(ApiErrorTest, RejectsEmptyJsonObject) {
    json j = json::object();

    EXPECT_THROW(
        j.get<ApiError>(),
        json::out_of_range
    );
}
