cmake_minimum_required(VERSION 3.14)
project(threadServer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    crow
    GIT_REPOSITORY https://github.com/CrowCpp/crow.git
    GIT_TAG master
)
FetchContent_MakeAvailable(crow)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.2
)
FetchContent_MakeAvailable(json)

include_directories(include)

add_executable(server
    src/main.cpp
    src/server.cpp
    src/thread_pool.cpp
)

target_link_libraries(server PRIVATE crow nlohmann_json::nlohmann_json pthread)
