#pragma once

#include <string>
#include <vector>

struct CliOptions {
	std::string configPath;
	std::string outputPath;
	std::vector<std::string> inputPaths;
};

CliOptions parseArguments(int argc, const char* const argv[]);