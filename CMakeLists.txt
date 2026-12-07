cmake_minimum_required(VERSION 3.16)

project(EspressoEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(nlohmann_json 3 QUIET)

add_executable(EspressoEngine
        main.cpp
        src/github/GitHubService.cpp
        src/analytics/ProductivityAnalyzer.cpp
        src/ai/AIInsights.cpp
        src/export/ReportExporter.cpp
)

# Project root lets main.cpp include "src/..." headers; src/ exposes the vendored "crow/..." headers
target_include_directories(EspressoEngine PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(EspressoEngine PRIVATE
        CURL::libcurl
        OpenSSL::SSL
        OpenSSL::Crypto
        Threads::Threads
)

if(nlohmann_json_FOUND)
    target_link_libraries(EspressoEngine PRIVATE nlohmann_json::nlohmann_json)
endif()

if(WIN32)
    target_link_libraries(EspressoEngine PRIVATE ws2_32 mswsock)
endif()
