include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
    URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
)

if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "Use the shared MSVC runtime for GoogleTest" FORCE)
endif()
set(BUILD_GMOCK OFF CACHE BOOL "Build Google Mock" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "Install GoogleTest" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(sound_processor_tests 
    cli_test.cpp 
    wav_test.cpp 
    config_test.cpp
    converter_factory_test.cpp
    converters_test.cpp
    processor_test.cpp
    application_test.cpp
)
target_link_libraries(sound_processor_tests PRIVATE sound_processor_core GTest::gtest_main)

# Register tests from source, as in task 1, for Windows paths with Cyrillic characters.
include(GoogleTest)
gtest_add_tests(TARGET sound_processor_tests)
