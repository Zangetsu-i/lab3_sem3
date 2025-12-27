cmake_minimum_required(VERSION 3.14)
project(DataStructures)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Для покрытия (опционально)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    option(ENABLE_COVERAGE "Enable coverage flags" ON)
    if(ENABLE_COVERAGE)
        add_compile_options(--coverage -O0 -g)
        add_link_options(--coverage)
    endif()
endif()

include_directories(${PROJECT_SOURCE_DIR}/include)

# ---- GoogleTest через FetchContent ----
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# ---- Тесты ----
set(TEST_SOURCES
    test/test_array.cpp
    test/test_forwardlist.cpp
    test/test_bst.cpp
    test/test_hashtable.cpp
    test/test_list.cpp
    test/test_queue.cpp
    test/test_stack.cpp
)

add_executable(data_structures_test
    ${TEST_SOURCES}
)

target_link_libraries(data_structures_test
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(data_structures_test)

# ---- Демонстрационный main ----
add_executable(data_structures_demo
    src/main.cpp
)

# ---- Цель coverage (если есть gcovr) ----
if(ENABLE_COVERAGE)
    find_program(GCOVR_PATH gcovr)
    if(GCOVR_PATH)
        add_custom_target(coverage
            COMMAND ${GCOVR_PATH}
                -r ${PROJECT_SOURCE_DIR}
                --html --html-details
                -o coverage.html
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Generating coverage report with gcovr"
        )
    endif()
endif()
