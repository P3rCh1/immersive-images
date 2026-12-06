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

find_package(Python3 REQUIRED COMPONENTS Interpreter)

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

# Mock server configuration

set(MOCK_SERVER_SCRIPT
    "${CMAKE_CURRENT_SOURCE_DIR}/integration/mock_server_control.py"
)

set(MOCK_SERVER_STATE
    "${CMAKE_CURRENT_BINARY_DIR}/mock_state"
)

# Start mock server

add_test(
    NAME MockServerStart
    COMMAND
        ${Python3_EXECUTABLE}
        "${MOCK_SERVER_SCRIPT}"
        start
        "${MOCK_SERVER_STATE}"
)

set_tests_properties(MockServerStart PROPERTIES
    FIXTURES_SETUP MockServer
    LABELS "integration"
    TIMEOUT 30
    RUN_SERIAL TRUE
)

# Integration test discovery

gtest_discover_tests(tui_integration_tests
    PROPERTIES
        LABELS "integration"
        FIXTURES_REQUIRED MockServer
        RUN_SERIAL TRUE
        TIMEOUT 90
        ENVIRONMENT "TEST_API_URL=http://127.0.0.1:18080"
)

# Stop mock server

add_test(
    NAME MockServerStop
    COMMAND
        ${Python3_EXECUTABLE}
        "${MOCK_SERVER_SCRIPT}"
        stop
        "${MOCK_SERVER_STATE}"
)

set_tests_properties(MockServerStop PROPERTIES
    FIXTURES_CLEANUP MockServer
    LABELS "integration"
    TIMEOUT 15
    RUN_SERIAL TRUE
)


