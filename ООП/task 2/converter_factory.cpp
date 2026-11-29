#include "converter_factory.h"

#include <stdexcept>
#include <utility>

void ConverterFactory::registerCreator(
    std::string name,
    std::unique_ptr<ConverterCreator> creator)
    /*
    добавляет пару «имя и создатель» в таблицу. 
    std::move передаёт владение создателем таблице. 
    Поле .second сообщает, удалось ли вставить новое имя.
    */
{
    if (name.empty() || !creator) {
        throw std::invalid_argument("A converter needs a name and a creator.");
    }

    if (!creators.emplace(name, std::move(creator)).second) {
        throw std::invalid_argument("Duplicate converter name: " + name);
    }
}

std::unique_ptr<Converter> ConverterFactory::create(
    const ConfigCommand& command, std::size_t inputCount) const
{
    const auto found = creators.find(command.name);
    //creators.find(command.name) ищет имя из конфига. 
    //Если его нет, сообщение об ошибке содержит номер строки

    if (found == creators.end()) {
        throw std::runtime_error(
            "Unknown converter at config line " +
            std::to_string(command.lineNumber) + ": " + command.name
        );
    }

    return found->second->create(command.arguments, inputCount);
    /*
    found->second->create(...) вызывает фабричный метод найденного создателя. 
    В тесте это AddMarkerCreator::create, а для команды mute - MuteCreator::create
    */
}