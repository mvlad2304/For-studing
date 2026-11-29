#pragma once

#include "converter_factory.h"

#include <cstdint>

class MuteConverter final : public Converter {
    //хранит уже разобранные секунды и использует их при вызове apply
public:
    MuteConverter(std::uint64_t startSeconds, std::uint64_t endSeconds);

    void apply(Samples& samples,
        const std::vector<Samples>& inputTracks) const override;

private:
    std::uint64_t startSeconds_;
    std::uint64_t endSeconds_;
};

class MuteCreator final : public ConverterCreator {
    //получает текстовые аргументы из конфига
public:
    std::unique_ptr<Converter> create(
        const std::vector<std::string>& arguments,
        std::size_t inputCount) const override;
};