#pragma once

#include "config.h"
#include "converter.h"

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class ConverterCreator {
public:
    virtual ~ConverterCreator() = default;

    virtual std::unique_ptr<Converter> create(
        const std::vector<std::string>& arguments,
        std::size_t inputCount) const = 0;
    //inputCount понадобится создателю mix, чтобы проверить, 
    // существует ли входной файл из ссылки вроде $2
    //std::unique_ptr владеет объектом и автоматически его освобождает
};

class ConverterFactory {
public:
    void registerCreator(std::string name,
        std::unique_ptr<ConverterCreator> creator);

    std::unique_ptr<Converter> create(const ConfigCommand& command,
        std::size_t inputCount) const;

private:
    std::unordered_map<std::string, std::unique_ptr<ConverterCreator>> creators;
    //creators — таблица «имя команды → создатель»
};