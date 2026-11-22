#include "cli.h"

#include <stdexcept>
#include <string>

CliOptions parseArguments(int argc, const char* const argv[]) {
    if (argc < 5) {
        throw std::invalid_argument(
            "Expected -c, a config file, an output file, and at least one input file."
        );
    }

    if (std::string(argv[1]) != "-c") {
        throw std::invalid_argument("Expected -c as the first argument.");
    }

    CliOptions options;
    options.configPath = argv[2];
    options.outputPath = argv[3];

    for (int index = 4; index < argc; ++index) {
        options.inputPaths.push_back(argv[index]);
    }

    return options;
}