cmake_minimum_required(VERSION 3.16)
project(starlineapicpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

# deps

find_package(OpenSSL REQUIRED)

include(FetchContent)

FetchContent_Declare(cpr GIT_REPOSITORY https://github.com/libcpr/cpr.git
                         GIT_TAG 1.15.1)
FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(cpr json)

# lib
add_library(starlineapi src/starline_api.cpp)
target_link_libraries(starlineapi PRIVATE cpr::cpr nlohmann_json::nlohmann_json OpenSSL::Crypto)
target_include_directories(starlineapi PUBLIC include)

# executable
add_executable(api-test tests/main.cpp)
target_link_libraries(api-test PRIVATE starlineapi)
