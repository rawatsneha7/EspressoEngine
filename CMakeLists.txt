cmake_minimum_required(VERSION 3.31)

project(EspressoEngine)

set(CMAKE_CXX_STANDARD 17)

find_package(CURL REQUIRED)

include_directories(
        C:/msys64/ucrt64/include
        src
)

link_directories(
        C:/msys64/ucrt64/lib
)

add_executable(EspressoEngine
        main.cpp
        src/github/GitHubService.cpp
        src/analytics/ProductivityAnalyzer.cpp
        src/ai/AIInsights.cpp
        src/export/ReportExporter.cpp
)

target_link_libraries(EspressoEngine
        CURL::libcurl
        ssl
        crypto
        ws2_32
        mswsock
)