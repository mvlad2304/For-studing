#include "converters/reverse.h"

#include "config.h"

#include <algorithm>
#include <stdexcept>

ReverseConverter::ReverseConverter(
    std::uint64_t startSeconds,
    std::uint64_t endSeconds)
    : startSeconds_(startSeconds), endSeconds_(endSeconds)
{
    if (endSeconds_ < startSeconds_) {
        throw std::runtime_error(
            "reverse end must be at or after start."
        );
    }
}

void ReverseConverter::apply(
    Samples& samples,
    const std::vector<Samples>&) const
    //При вызове apply секунды превращаются в индексы. 
    //За это отвечает функция sampleIndexAt
{
    const auto start = sampleIndexAt(
        startSeconds_,
        samples.size()
    );

    const auto end = sampleIndexAt(
        endSeconds_,
        samples.size()
    );

    //разворот выполняет std::reverse из <algorithm>
    std::reverse(
        samples.begin() + start,
        samples.begin() + end
        //samples.begin() — итератор на первый сэмпл. 
        //Прибавление индекса передвигает его к нужному сэмплу.
    );
}

std::unique_ptr<Converter> ReverseCreator::create(
    const std::vector<std::string>& arguments,
    std::size_t) const
    //пустой std::size_t это inputCount из интерфейса
{
    if (arguments.size() != 2) {
        throw std::runtime_error(
            "reverse expects start and end in seconds."
        );
    }

    const auto start = parseSeconds(arguments[0]);
    const auto end = parseSeconds(arguments[1]);

    return std::make_unique<ReverseConverter>(start, end);
}
/*
Сначала ReverseCreator::create разбирает аргументы
Проверяет количество аргументов, переводит строки в числа через parseSeconds и создаёт ReverseConverter.

Затем конструктор проверяет порядок границ

*/