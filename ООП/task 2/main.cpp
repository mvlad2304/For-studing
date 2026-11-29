/*
cmake --build .\out\build\x64-Debug

программа:
.\out\build\x64-Debug\sound_processor.exe -c config.txt output.wav input.wav

тесты:
ctest --test-dir .\out\build\x64-Debug --output-on-failure

если собираешь впервые:
cmake -S . -B .\out\build\x64-Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
*/





#include <cli.h>

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[])
{
    try {
        const CliOptions options = parseArguments(argc, argv);

        std::cout << "Config: " << options.configPath << '\n';
        std::cout << "Output: " << options.outputPath << '\n';
        std::cout << "Inputs:\n";

        for (const std::string& inputPath : options.inputPaths) {
            std::cout << " " << inputPath << '\n';
        }
    }
    catch (const std::invalid_argument& error) {
        std::cerr << "Error: " << error.what() << '\n';
        std::cerr << "Usage: sound_processor -c <config.txt> <output.wav> "
            "<input.wav> [input2.wav ...]\n";
        return 1;
    }

    return 0;
}