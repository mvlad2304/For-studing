#pragma once

#include "converter_factory.h"

#include <cstdint>

class ReverseConverter final : public Converter {
public:
    ReverseConverter(std::uint64_t startSeconds,
        std::uint64_t endSeconds);

    void apply(
        Samples& samples,
        const std::vector<Samples>& inputTracks) const override;

private:
    std::uint64_t startSeconds_;
    std::uint64_t endSeconds_;
};

class ReverseCreator final : public ConverterCreator {
public:
    std::unique_ptr<Converter> create(
        const std::vector<std::string>& arguments,
        std::size_t inputCount) const override;
};