cmake_minimum_required(VERSION 3.20...3.24)
project(SoundProcessor LANGUAGES CXX)

add_library(sound_processor_core STATIC
    cli.h
    cli.cpp
    config.h
    config.cpp
    audio.h
    converter.h
    converter_factory.h
    converter_factory.cpp
    processor.h
    processor.cpp
    application.h
    application.cpp
    converters/mute.h
    converters/mute.cpp
    converters/mix.h
    converters/mix.cpp
    converters/reverse.h
    converters/reverse.cpp
    wav.h
    wav.cpp
)
target_include_directories(sound_processor_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(sound_processor_core PUBLIC cxx_std_17)

add_executable(sound_processor main.cpp)
target_link_libraries(sound_processor PRIVATE sound_processor_core)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
