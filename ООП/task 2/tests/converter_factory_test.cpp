#include "converter_factory.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

    class AddMarkerConverter final : public Converter {
    public:
        void apply(Samples& samples, const std::vector<Samples>&) const override
        {
            samples.push_back(42);
        }
    };

    class AddMarkerCreator final : public ConverterCreator {
    public:
        std::unique_ptr<Converter> create(
            const std::vector<std::string>& arguments,
            std::size_t inputCount) const override
        {
            const std::vector<std::string> expectedArguments{ "$2" };
            EXPECT_EQ(arguments, expectedArguments);
            EXPECT_EQ(inputCount, 2u);

            return std::make_unique<AddMarkerConverter>();
        }
    };

}  // namespace

//выбирает создателя по имени, передаёт параметры и возвращает конвертер
TEST(ConverterFactoryTest, CreatesRegisteredConverter)
{
    ConverterFactory factory;
    factory.registerCreator("marker", std::make_unique<AddMarkerCreator>());

    const ConfigCommand command{ "marker", {"$2"}, 5 };
    const std::vector<Samples> inputTracks{ {10}, {20} };
    auto converter = factory.create(command, inputTracks.size());
    ASSERT_NE(converter, nullptr);

    Samples samples{ 10 };
    converter->apply(samples, inputTracks);

    const Samples expected{ 10, 42 };
    EXPECT_EQ(samples, expected);
}

//сообщает об ошибке при неизвестном имени команды
TEST(ConverterFactoryTest, RejectsUnknownConverter)
{
    ConverterFactory factory;
    const ConfigCommand command{ "unknown", {}, 3 };

    EXPECT_THROW(factory.create(command, 1), std::runtime_error);
}

//отклоняет повторную регистрацию одного имени
TEST(ConverterFactoryTest, RejectsDuplicateName)
{
    ConverterFactory factory;
    factory.registerCreator("marker", std::make_unique<AddMarkerCreator>());

    EXPECT_THROW(
        factory.registerCreator("marker", std::make_unique<AddMarkerCreator>()),
        std::invalid_argument
    );
}

//отклоняет пустое имя или отсутствующего создателя
TEST(ConverterFactoryTest, RejectsEmptyNameOrMissingCreator)
{
    ConverterFactory factory;

    EXPECT_THROW(
        factory.registerCreator("", std::make_unique<AddMarkerCreator>()),
        std::invalid_argument
    );
    EXPECT_THROW(factory.registerCreator("marker", nullptr), std::invalid_argument);
}