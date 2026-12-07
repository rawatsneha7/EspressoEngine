cmake_minimum_required(VERSION 3.16)

project(EspressoEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ESPRESSO_BUILD_TESTS "Build unit tests" ON)

find_package(CURL REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(nlohmann_json 3 QUIET)

# Core library: everything except the HTTP server, so tests can link it without Crow.
add_library(espresso_core
        src/github/GitHubService.cpp
        src/analytics/ProductivityAnalyzer.cpp
        src/ai/AIInsights.cpp
        src/export/ReportExporter.cpp
)
target_include_directories(espresso_core PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(espresso_core PUBLIC CURL::libcurl)
if(nlohmann_json_FOUND)
    target_link_libraries(espresso_core PUBLIC nlohmann_json::nlohmann_json)
endif()

# REST server (Crow headers are vendored in src/crow)
add_executable(EspressoEngine main.cpp)
target_include_directories(EspressoEngine PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(EspressoEngine PRIVATE
        espresso_core
        OpenSSL::SSL
        OpenSSL::Crypto
        Threads::Threads
)
if(WIN32)
    target_link_libraries(EspressoEngine PRIVATE ws2_32 mswsock)
endif()

if(ESPRESSO_BUILD_TESTS)
    enable_testing()
    add_executable(espresso_tests tests/test_core.cpp)
    target_link_libraries(espresso_tests PRIVATE espresso_core)
    add_test(NAME core COMMAND espresso_tests)
endif()
