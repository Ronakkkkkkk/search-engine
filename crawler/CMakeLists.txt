cmake_minimum_required(VERSION 3.20)

project(SearchCrawler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

include_directories(include)

add_executable(
    crawler
    src/main.cpp
    src/crawler.cpp
    src/downloader.cpp
    src/parser.cpp
    src/url_manager.cpp
    src/thread_pool.cpp
)

target_link_libraries(
    crawler
    CURL::libcurl
)