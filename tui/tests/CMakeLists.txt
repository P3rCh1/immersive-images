# Unit tests

add_executable(tui_unit_tests
    unit/mouse_tracker_test.cpp
    unit/parse_utils_test.cpp
    unit/platform_utils_test.cpp
    unit/enums_test.cpp
    unit/settings_test.cpp
    unit/image_test.cpp
    unit/error_test.cpp

    ../src/utils/mouse_tracker.cpp
    ../src/utils/parse_utils.cpp
    ../src/utils/platform_utils.cpp
    ../src/models/enums.cpp
)

target_include_directories(tui_unit_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(tui_unit_tests PRIVATE
    GTest::gtest_main
    nlohmann_json::nlohmann_json
)

include(GoogleTest)

gtest_discover_tests(tui_unit_tests
    PROPERTIES LABELS "unit"
)

# Integration tests

add_executable(tui_integration_tests
    integration/api_client_test.cpp

    ../src/api_client.cpp
    ../src/models/enums.cpp
)

target_include_directories(tui_integration_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(tui_integration_tests PRIVATE
    GTest::gtest_main
    nlohmann_json::nlohmann_json
    cpr::cpr
)

gtest_discover_tests(tui_integration_tests
    PROPERTIES
        LABELS "integration"
        RUN_SERIAL TRUE
        TIMEOUT 90
)


