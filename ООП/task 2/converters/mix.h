#pragma once

#include "converter_factory.h"

#include <cstddef>
#include <cstdint>


class MixConverter final : public Converter {
    //хранит готовые значения и выполняет смешивание
public:
    MixConverter(std::size_t inputIndex,
        std::uint64_t startSeconds);

    void apply(Samples& samples,
        const std::vector<Samples>& inputTracks) const override;

private:
    std::size_t inputIndex_;
    std::uint64_t startSeconds_;
};

class MixCreator final : public ConverterCreator {
    //получает текстовые аргументы из конфига и создаёт конвертор
public:
    std::unique_ptr<Converter> create(
        const std::vector<std::string>& arguments,
        std::size_t inputCount) const override;
};