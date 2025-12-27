cmake_minimum_required(VERSION 3.14)
project(StaticVectorLib)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- THE FIX IS HERE ---
# Force GoogleTest to use the shared (dynamic) C runtime, matching Visual Studio's default.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

include_directories(include)

add_executable(run_tests tests/test_main.cpp)

target_link_libraries(run_tests GTest::gtest_main)