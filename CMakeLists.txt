cmake_minimum_required(VERSION 3.14)

project(zork_parser_tests C)

include(CTest)
include(FetchContent)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

FetchContent_Declare(
    unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG v2.6.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(unity)

add_executable(test_parser
    tests/test_parser.c
    src/parser.c
)
target_link_libraries(test_parser PRIVATE unity)
target_include_directories(test_parser PRIVATE src)

add_test(NAME parser COMMAND test_parser)
