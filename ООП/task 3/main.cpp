/*
cmake --build .\out\build\x64-Debug

программа:
.\out\build\x64-Debug\mini_doom.exe

тесты:
ctest --test-dir .\out\build\x64-Debug --output-on-failure

если собираешь впервые:
cmake -S . -B .\out\build\x64-Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
*/

#include "level.h"

#include <exception>
#include <fstream>
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc > 2) {
        std::cerr << "Usage: mini_doom [map-file]\n";
        return 1;
    }

    const char* path = argc == 2 ? argv[1] : "maps/level1.txt";
    std::ifstream input(path);
    if (!input) {
        std::cerr << "Cannot open map: " << path << '\n';
        return 1;
    }

    try {
        const Level level = Level::read(input);
        std::cout << "Map loaded: " << level.width() << " x " << level.height() << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << "Invalid map (" << path << "): " << error.what() << '\n';
        return 1;
    }

    return 0;
}
