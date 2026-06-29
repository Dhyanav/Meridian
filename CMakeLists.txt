cmake_minimum_required(VERSION 3.20)

project(Meridian
    VERSION 1.0.0
    DESCRIPTION "C++ Framework for Graph Generation, Algorithm Benchmarking, and Performance Analysis"
    LANGUAGES CXX
)

# ── C++20 ──────────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Meridian ${PROJECT_VERSION} — build type: ${CMAKE_BUILD_TYPE}")

# Export compile_commands.json for VS Code IntelliSense / clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── Compiler flags ─────────────────────────────────────────────────────────
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wno-unused-parameter
    )
elseif(MSVC)
    add_compile_options(/W4 /permissive-)
endif()

# ── Dependencies via FetchContent ──────────────────────────────────────────
include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
    GIT_SHALLOW    TRUE
)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)

# Prevent GoogleTest from overriding compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(nlohmann_json googletest)

# ── Source collection ──────────────────────────────────────────────────────
file(GLOB CORE_SOURCES       "src/core/*.cpp")
file(GLOB UTILS_SOURCES      "src/utils/*.cpp")
file(GLOB ALGO_SOURCES       "src/algorithms/*.cpp")
file(GLOB GEN_SOURCES        "src/generators/*.cpp")
file(GLOB BENCH_SOURCES      "src/benchmark/*.cpp")

set(MERIDIAN_LIB_SOURCES
    ${CORE_SOURCES}
    ${UTILS_SOURCES}
    ${ALGO_SOURCES}
    ${GEN_SOURCES}
    ${BENCH_SOURCES}
)

# ── Static library ─────────────────────────────────────────────────────────
add_library(meridian_lib STATIC ${MERIDIAN_LIB_SOURCES})

target_include_directories(meridian_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(meridian_lib
    PUBLIC
        nlohmann_json::nlohmann_json
)

# ── Main executable ────────────────────────────────────────────────────────
add_executable(meridian src/main.cpp)

target_link_libraries(meridian
    PRIVATE
        meridian_lib
)

# Ensure output directories exist at configure time
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/results)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/plots)

# ── Tests ──────────────────────────────────────────────────────────────────
enable_testing()

file(GLOB TEST_SOURCES "tests/test_*.cpp")

add_executable(meridian_tests ${TEST_SOURCES})

target_link_libraries(meridian_tests
    PRIVATE
        meridian_lib
        GTest::gtest
        GTest::gtest_main
)

target_include_directories(meridian_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

include(GoogleTest)
gtest_discover_tests(meridian_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# ── Summary ────────────────────────────────────────────────────────────────
message(STATUS "Sources  : ${CMAKE_CURRENT_SOURCE_DIR}/src")
message(STATUS "Includes : ${CMAKE_CURRENT_SOURCE_DIR}/include")
message(STATUS "Binary   : ${CMAKE_CURRENT_BINARY_DIR}/meridian")
