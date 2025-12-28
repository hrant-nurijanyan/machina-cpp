include(FetchContent)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

# For Windows: prevent overriding parent project settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(machina_tests
    machina_tests.cpp
)

target_link_libraries(machina_tests
    PRIVATE
        machina
        GTest::gtest
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(machina_tests)
