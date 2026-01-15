cmake_minimum_required(VERSION 3.15)
project(PredictionEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library: everything in src except main.cpp
file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)
list(FILTER LIB_SOURCES EXCLUDE REGEX ".*/main\\.cpp$")

add_library(PredictionEngineLib ${LIB_SOURCES})
target_include_directories(PredictionEngineLib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Executable: main.cpp
add_executable(PredictionEngine src/main.cpp)
target_link_libraries(PredictionEngine PRIVATE PredictionEngineLib)

# ----------------------------
# Unit testing (GoogleTest)
# ----------------------------
include(FetchContent)
enable_testing()

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)


set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_subdirectory(tests)
