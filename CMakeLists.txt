cmake_minimum_required(VERSION 3.16)
project(pingpong LANGUAGES CXX)

add_executable(pingpong src/main.cpp)
target_compile_features(pingpong PRIVATE cxx_std_20)

find_package(CURL REQUIRED)
target_link_libraries(pingpong PRIVATE CURL::libcurl)
