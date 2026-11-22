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
        std::cout << "Config:\n";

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