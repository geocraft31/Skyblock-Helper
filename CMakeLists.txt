cmake_minimum_required(VERSION 3.16)
project(Skyblock-Helper LANGUAGES CXX)

option(test "Build all tests." OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

include(FetchContent)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v6.1.9
)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG v1.17.0
)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.2
)

FetchContent_MakeAvailable(ftxui googletest nlohmann_json)

add_library(
    core_lib
    SRC/HypixelApi.cpp
    SRC/Table.cpp
    SRC/Item.cpp
    SRC/Recipe.cpp
    SRC/Util.cpp
)
add_executable(app SRC/main.cpp)

find_package(CURL REQUIRED)

target_link_libraries(
    core_lib
    PUBLIC ftxui::screen
    PUBLIC ftxui::component
    PUBLIC ftxui::dom
    PUBLIC nlohmann_json::nlohmann_json
    PUBLIC CURL::libcurl
)
target_include_directories(
    core_lib
    PUBLIC SRC
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/external/httplib
)
target_link_libraries(app PRIVATE core_lib)

#############################
#          Testing          #
#############################

if(test)
  enable_testing()

  add_executable(testHypixelAPI tests/testHypixelAPI.cpp)

  target_include_directories(testHypixelAPI PRIVATE SRC)

  target_link_libraries(testHypixelAPI PRIVATE core_lib gtest gtest_main)

  add_test(NAME Hypixel-API COMMAND testHypixelAPI)
endif()
