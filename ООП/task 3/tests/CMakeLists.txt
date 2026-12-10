include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "Build Google Mock" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "Install GoogleTest" FORCE)

if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL
        "Use the shared MSVC runtime for GoogleTest" FORCE
    )
endif()

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    URL_HASH SHA256=40d4ec942217dcc84a9ebe2a68584ada7d4a33a8ee958755763278ea1c5e18ff
)

FetchContent_MakeAvailable(googletest)

add_executable(mini_doom_tests 
geometry_test.cpp
level_test.cpp
world_test.cpp
renderer_test.cpp
camera_test.cpp
player_test.cpp
projectile_test.cpp
    melee_enemy_test.cpp

)

target_link_libraries(mini_doom_tests PRIVATE
    mini_doom_core
    GTest::gtest_main
)

if(MSVC)
    target_compile_options(mini_doom_tests PRIVATE /W4 /utf-8 /permissive-)
endif()

include(GoogleTest)
gtest_add_tests(TARGET mini_doom_tests)