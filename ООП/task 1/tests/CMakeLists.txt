include(FetchContent)

# Keep the dependency reproducible and verify the downloaded archive.
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    URL_HASH SHA256=40d4ec942217dcc84a9ebe2a68584ada7d4a33a8ee958755763278ea1c5e18ff
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# Use the same MSVC runtime as the rest of the project.
if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "Use the shared MSVC runtime" FORCE)
endif()
set(BUILD_GMOCK OFF CACHE BOOL "Google Mock is not needed by BigInt tests" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "Do not install GoogleTest" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(BigIntTests BigIntTests.cpp)
target_link_libraries(BigIntTests PRIVATE bigint GTest::gtest_main)

# Scan TEST(...) declarations without creating discovery JSON files in a
# non-ASCII Windows path (the project folder contains Cyrillic characters).
include(GoogleTest)
gtest_add_tests(TARGET BigIntTests SOURCES BigIntTests.cpp)
