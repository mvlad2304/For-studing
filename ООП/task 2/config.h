#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <iosfwd>
#include <string>
#include <string_view>
#include <vector>

struct ConfigCommand {
	std::string name;
	std::vector<std::string> arguments;
	std::size_t lineNumber;
};

std::vector<ConfigCommand> readConfig(std::istream& input);
std::vector<ConfigCommand> readConfigFile(const std::filesystem::path& path);
std::size_t parseInputReference(std::string_view reference, std::size_t inputCount);
std::uint64_t parseSeconds(std::string_view text);
