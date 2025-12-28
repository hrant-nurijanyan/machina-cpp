cmake_minimum_required(VERSION 3.28)
project(machina VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(machina INTERFACE)
target_include_directories(machina INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ---- Tests ----
option(MACHINA_BUILD_TESTS "Build Machina tests" ON)

if (MACHINA_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
