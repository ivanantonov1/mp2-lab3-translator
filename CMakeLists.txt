cmake_minimum_required(VERSION 3.14)
project(translator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(test_translator
  test/test_vector.cpp
  test/test_stack.cpp
  test/test_queue.cpp
  test/test_translator.cpp
)
target_include_directories(test_translator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(test_translator PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_translator)
