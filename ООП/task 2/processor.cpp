#include "processor.h"

#include "converter_factory.h"
#include "converters/mute.h"
#include "converters/mix.h"
#include "converters/reverse.h"

#include <memory>
#include <stdexcept>

Samples processAudio(
    const std::vector<Samples>& inputTracks,
    const std::vector<ConfigCommand>& commands)
{
    if (inputTracks.empty()) { //проверка
        throw std::runtime_error(
            "At least one input track is required."
        );
    }

    ConverterFactory factory; //создаём фабрику

    //регистрируем 3 создателя
    factory.registerCreator(
        "mute",
        std::make_unique<MuteCreator>()
    );

    factory.registerCreator(
        "mix",
        std::make_unique<MixCreator>()
    );

    factory.registerCreator(
        "reverse",
        std::make_unique<ReverseCreator>()
    );

    //создаём текущий результат
    Samples result = inputTracks.front(); 
    //front() возвращает первый элемент вектора - первую исходную дорожку

    for (const auto& command : commands) {
        //Сначала фабрика создаёт конвертер
        auto converter = factory.create(
            command,
            inputTracks.size()
        ); //Она выбирает создателя по command.name и передаёт ему аргументы

        //Затем созданный конвертер обрабатывает результат
        converter->apply(result, inputTracks);
    }

    return result;
}