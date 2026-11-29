#include "converters/mute.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>

//создаёт mute через фабрику и заглушает ровно интервал [1, 2)
TEST(MuteTest, SilencesOnlySelectedInterval)
{
    ConverterFactory factory;
    factory.registerCreator("mute", std::make_unique<MuteCreator>());

    const ConfigCommand command{ "mute", {"1", "2"}, 1 };
    auto converter = factory.create(command, 1);
    ASSERT_NE(converter, nullptr);

    Samples samples(2 * samplesPerSecond + 1, 7);
    converter->apply(samples, {});

    Samples expected(samplesPerSecond, 7);
    expected.resize(2 * samplesPerSecond, 0);
    expected.push_back(7);

    EXPECT_EQ(samples, expected);
}

//заглушает до конца записи, если правая граница дальше её длины
TEST(MuteTest, ClampsEndToTrackLength)
{
    Samples samples{ 4, 5, 6 };
    const MuteConverter converter(0, 3);

    converter.apply(samples, {});

    const Samples expected{ 0, 0, 0 };
    EXPECT_EQ(samples, expected);
}

//сохраняет сэмплы, если весь интервал лежит после конца записи
TEST(MuteTest, LeavesTrackWhenIntervalStartsPastEnd)
{
    Samples samples{ 4, 5, 6 };
    const MuteConverter converter(1, 2);

    converter.apply(samples, {});

    const Samples expected{ 4, 5, 6 };
    EXPECT_EQ(samples, expected);
}

//отклоняет неверное число аргументов и недопустимые границы
TEST(MuteTest, RejectsInvalidArguments)
{
    const MuteCreator creator;

    EXPECT_THROW(creator.create({ "0" }, 1), std::runtime_error);
    EXPECT_THROW(creator.create({ "-1", "2" }, 1), std::runtime_error);
    EXPECT_THROW(creator.create({ "0", "2x" }, 1), std::runtime_error);
    EXPECT_THROW(creator.create({ "2", "1" }, 1), std::runtime_error);
}