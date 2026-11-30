#include "mix.h"

#include "config.h"

#include <algorithm>
#include <stdexcept>

MixConverter::MixConverter(std::size_t inputIndex,
    std::uint64_t startSeconds)
    : inputIndex_(inputIndex), startSeconds_(startSeconds)
{
}

void MixConverter::apply(
    Samples& samples,
    const std::vector<Samples>& inputTracks) const
{
    if (inputIndex_ >= inputTracks.size()) {
        throw std::runtime_error("mix input track is missing.");
    }

    const auto& other = inputTracks[inputIndex_];

    const auto start = sampleIndexAt(
        startSeconds_,
        samples.size()
    );

    const auto overlap = std::min(
        samples.size() - start,
        other.size()
    );

    for (std::size_t index = 0; index < overlap; ++index) {
        const auto sum =
            static_cast<std::int32_t>(samples[start + index])
            + other[index];

        samples[start + index] =
            static_cast<std::int16_t>(sum / 2);
    }
}

std::unique_ptr<Converter> MixCreator::create(
    const std::vector<std::string>& arguments,
    std::size_t inputCount) const
{
    if (arguments.size() != 2) {
        throw std::runtime_error(
            "mix expects an input reference and start in seconds."
        );
    }

    const auto inputIndex =
        parseInputReference(arguments[0], inputCount);

    const auto start = parseSeconds(arguments[1]);

    return std::make_unique<MixConverter>(inputIndex, start);
}

/*
на примере mix $2 10

Сначала работает MixCreator::create. Он проверяет, что передали ровно два аргумента. Затем функции переводят текст в числа:
parseInputReference("$2", inputCount) → 1
parseSeconds("10")                   → 10

после этого std::make_unique создаёт MixConverter который запоминает 1 и 10

Когда вызывают apply, конвертер выбирает исходную дорожку
const auto& other = inputTracks[inputIndex_];
где other - ссылка на нужный массив сэмплов

затем вычилсяется начало смешивания (24)

затем вычисляется число сэмплов которые можно смешать (29)
*/
