#include "config.h"

#include <charconv>
#include <fstream>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <utility>

std::vector<ConfigCommand> readConfig(std::istream& input)
{
//читает по одной строке. 
// erase удаляет всё от # до конца строки. 
// Затем >> берёт первое слово как имя команды, 
// а последующие слова складывает в arguments. 
// Если первого слова нет, continue переходит к следующей строке.
    std::vector<ConfigCommand> commands;
    std::string line;
    std::size_t lineNumber = 0;

    while (std::getline(input, line)) {
        ++lineNumber;

        const auto commentPosition = line.find('#');
        if (commentPosition != std::string::npos) {
            line.erase(commentPosition);
        }

        std::istringstream tokens(line);
        ConfigCommand command{};
        if (!(tokens >> command.name)) {
            continue;
        }

        command.lineNumber = lineNumber;

        std::string argument;
        while (tokens >> argument) {
            command.arguments.push_back(argument);
        }

        commands.push_back(std::move(command));
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Cannot read config.");
    }

    return commands;
}

    std::vector<ConfigCommand> readConfigFile(const std::filesystem::path& path)
    {
        //открывает текстовый файл и передаёт поток в readConfig. 
        std::ifstream input(path);
        if (!input) {
            throw std::runtime_error("Cannot open config file: " + path.u8string());
        }

        return readConfig(input);
    }

std::size_t parseInputReference(std::string_view reference, std::size_t inputCount)
/*
начинает разбор сразу после $. 
std::from_chars записывает число в fileNumber. 
Условие result.ptr != last ловит остаток после числа, 
например x в $2x. После проверки диапазона вычитаем 1 и получаем индекс для inputPaths
*/
{
    if (reference.size() < 2 || reference.front() != '$') {
        throw std::runtime_error("Expected an input reference such as $2.");
    }

    const char* first = reference.data() + 1;
    const char* last = reference.data() + reference.size();
    std::size_t fileNumber = 0;
    const auto result = std::from_chars(first, last, fileNumber);

    if (result.ec != std::errc{} || result.ptr != last || fileNumber == 0) {
        throw std::runtime_error("Invalid input reference: " + std::string(reference));
    }

    if (fileNumber > inputCount) {
        throw std::runtime_error("Input reference out of range: " + std::string(reference));
    }

    return fileNumber - 1;
}

std::uint64_t parseSeconds(std::string_view text)
{
    if (text.empty()) {
        throw std::runtime_error("Expected time in whole non-negative seconds.");
    }

    std::uint64_t seconds = 0;
    const char* last = text.data() + text.size();
    const auto result = std::from_chars(text.data(), last, seconds);

    if (result.ec != std::errc{} || result.ptr != last) {
        throw std::runtime_error("Invalid time in seconds: " + std::string(text));
    }

    return seconds;
}