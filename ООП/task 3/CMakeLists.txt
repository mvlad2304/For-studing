cmake_minimum_required(VERSION 3.24)
project(MiniDoom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(mini_doom_core STATIC
    src/geometry.h
    src/geometry.cpp
    src/level.h
    src/level.cpp
    src/game_object.h
    src/game_context.h
    src/world.h
    src/world.cpp
    src/renderer.h
    src/renderer.cpp
    src/camera.h
    src/camera.cpp
    src/player.h
    src/player.cpp
    src/projectile.h
    src/projectile.cpp
    src/raycast.h
    src/raycast.cpp
    src/scene_marker.h
    src/melee_enemy.h
    src/melee_enemy.cpp


)
target_include_directories(mini_doom_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

add_executable(mini_doom main.cpp)
target_link_libraries(mini_doom PRIVATE mini_doom_core)

if(MSVC)
    target_compile_options(mini_doom_core PRIVATE /W4 /utf-8 /permissive-)
    target_compile_options(mini_doom PRIVATE /W4 /utf-8 /permissive-)
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()