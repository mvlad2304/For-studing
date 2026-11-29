#include "converters/mute.h"

#include "config.h"

#include <stdexcept>

MuteConverter::MuteConverter(std::uint64_t startSeconds,
    std::uint64_t endSeconds)
    : startSeconds_(startSeconds), endSeconds_(endSeconds)
    //Конструктор проверяет порядок границ.Если конец раньше начала, команда ошибочна
{
    if (endSeconds_ < startSeconds_) {
        throw std::runtime_error("mute end must be at or after start.");
    }
}

void MuteConverter::apply(Samples& samples, const std::vector<Samples>&) const
//переводит секунды в индексы и ставит нули. 
//Условие index < end оставляет правую границу за пределами интервала.
{
    const auto start = sampleIndexAt(startSeconds_, samples.size());
    const auto end = sampleIndexAt(endSeconds_, samples.size());

    for (auto index = start; index < end; ++index) {
        samples[index] = 0;
    }
}

std::unique_ptr<Converter> MuteCreator::create(
    const std::vector<std::string>& arguments, std::size_t) const
    //проверяет количество аргументов, переводит их в секунды и создаёт MuteConverter
{
    if (arguments.size() != 2) {
        throw std::runtime_error("mute expects start and end in seconds.");
    }

    const auto start = parseSeconds(arguments[0]);
    const auto end = parseSeconds(arguments[1]);

    return std::make_unique<MuteConverter>(start, end);
}