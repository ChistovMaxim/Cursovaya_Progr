cmake_minimum_required(VERSION 3.14)

project(CourseWork LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    add_compile_definitions(_WIN32_WINNT=0x0601)
endif()

include(FetchContent)

FetchContent_Declare(
    sockpp
    GIT_REPOSITORY https://github.com/fpagliughi/sockpp
    GIT_TAG e6c4688a576d95f42dd7628cefe68092f6c5cd0f
)

FetchContent_MakeAvailable(sockpp)

if(WIN32)
    set_target_properties(sockpp PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
endif()

add_executable(
    client
    client/main.cpp
    general/PPM.cpp
    general/Protocol.cpp
)

add_executable(
    server
    server/main.cpp
    general/PPM.cpp
    general/Protocol.cpp
)

target_include_directories(client PRIVATE general)

target_include_directories(server PRIVATE
    general
    server/filters
)

target_link_libraries(client PRIVATE sockpp)
target_link_libraries(server PRIVATE sockpp)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
    course_tests
    tests/Tests.cpp
    general/PPM.cpp
)

target_include_directories(course_tests PRIVATE
    general
    server/filters
)

target_link_libraries(course_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(course_tests)