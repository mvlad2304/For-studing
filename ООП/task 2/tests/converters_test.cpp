#include "converters/mute.h"
#include "converters/mix.h"
#include "converters/reverse.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <vector>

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

//смешивает выбранный вход с текущей дорожкой с заданной секунды
TEST(MixTest, MixesSelectedInputAtOffset)
{
    ConverterFactory factory;
    factory.registerCreator("mix", std::make_unique<MixCreator>());

    const std::vector<Samples> inputTracks{
        {99, 99},
        {3000, -3000}
    };

    const ConfigCommand command{ "mix", {"$2", "1"}, 1 };
    auto converter = factory.create(command, inputTracks.size());

    ASSERT_NE(converter, nullptr);

    Samples samples(samplesPerSecond + 3, 1000);

    Samples expected = samples;
    expected[samplesPerSecond] = 2000;
    expected[samplesPerSecond + 1] = -1000;

    converter->apply(samples, inputTracks);

    EXPECT_EQ(samples, expected);

    const std::vector<Samples> expectedInputs{
        {99, 99},
        {3000, -3000}
    };

    EXPECT_EQ(inputTracks, expectedInputs);
}

//считает среднее на крайних значениях и сохраняет длину результата
TEST(MixTest, HandlesExtremeSamplesAndLongerInput)
{
    Samples samples{ 32767, -32768, -2 };

    const std::vector<Samples> inputTracks{
        {32767, -32768, 1, 9}
    };

    const MixConverter converter(0, 0);

    converter.apply(samples, inputTracks);

    const Samples expected{ 32767, -32768, 0 };

    EXPECT_EQ(samples, expected);
}

//сохраняет дорожку при начале смешивания после её конца
TEST(MixTest, LeavesTrackWhenOffsetIsPastEnd)
{
    Samples samples{ 1000, 2000 };
    const std::vector<Samples> inputTracks{ {3000} };

    const MixConverter converter(0, 1);

    converter.apply(samples, inputTracks);

    const Samples expected{ 1000, 2000 };

    EXPECT_EQ(samples, expected);
}

//отклоняет неверное число аргументов, отсутствующий вход и отрицательное время
TEST(MixTest, RejectsInvalidArguments)
{
    const MixCreator creator;

    EXPECT_THROW(
        creator.create({ "$2" }, 2),
        std::runtime_error
    );

    EXPECT_THROW(
        creator.create({ "$3", "0" }, 2),
        std::runtime_error
    );

    EXPECT_THROW(
        creator.create({ "$2", "-1" }, 2),
        std::runtime_error
    );
}

//сообщает об отсутствии дорожки при вызове apply
TEST(MixTest, RejectsMissingTrackAtApply)
{
    Samples samples{ 1000 };
    const std::vector<Samples> inputTracks{ {3000} };

    const MixConverter converter(1, 0);

    EXPECT_THROW(
        converter.apply(samples, inputTracks),
        std::runtime_error
    );
}

//создаёт reverse через фабрику и разворачивает только интервал [1, 2)
TEST(ReverseTest, ReversesOnlySelectedInterval)
{
    ConverterFactory factory;
    factory.registerCreator(
        "reverse",
        std::make_unique<ReverseCreator>()
    );

    const ConfigCommand command{ "reverse", {"1", "2"}, 1 };
    auto converter = factory.create(command, 1);

    ASSERT_NE(converter, nullptr);

    Samples samples(2 * samplesPerSecond + 1, 9);
    samples[samplesPerSecond] = 10;
    samples[samplesPerSecond + 1] = 20;
    samples[2 * samplesPerSecond - 1] = 30;

    Samples expected(2 * samplesPerSecond + 1, 9);
    expected[samplesPerSecond] = 30;
    expected[2 * samplesPerSecond - 2] = 20;
    expected[2 * samplesPerSecond - 1] = 10;

    converter->apply(samples, {});

    EXPECT_EQ(samples, expected);
}

//ограничивает конец интервала длиной записи
TEST(ReverseTest, ClampsEndToTrackLength)
{
    Samples samples{ 1, 2, 3, 4 };
    const ReverseConverter converter(0, 10);

    converter.apply(samples, {});

    const Samples expected{ 4, 3, 2, 1 };

    EXPECT_EQ(samples, expected);
}

//сохраняет дорожку, если интервал начинается после конца записи
TEST(ReverseTest, LeavesTrackWhenIntervalStartsPastEnd)
{
    Samples samples{ 1, 2, 3 };
    const ReverseConverter converter(1, 2);

    converter.apply(samples, {});

    const Samples expected{ 1, 2, 3 };

    EXPECT_EQ(samples, expected);
}

//сохраняет дорожку при одинаковых границах интервала
TEST(ReverseTest, LeavesTrackWhenIntervalIsEmpty)
{
    Samples samples{ 1, 2, 3 };
    const ReverseConverter converter(0, 0);

    converter.apply(samples, {});

    const Samples expected{ 1, 2, 3 };

    EXPECT_EQ(samples, expected);
}

//без ошибки обрабатывает пустую дорожку
TEST(ReverseTest, HandlesEmptyTrack)
{
    Samples samples;
    const ReverseConverter converter(0, 2);

    EXPECT_NO_THROW(converter.apply(samples, {}));
    EXPECT_TRUE(samples.empty());
}

//отклоняет неверные аргументы команды
TEST(ReverseTest, RejectsInvalidArguments)
{
    const ReverseCreator creator;

    EXPECT_THROW(
        creator.create({ "0" }, 1),
        std::runtime_error
    );

    EXPECT_THROW(
        creator.create({ "0", "1", "2" }, 1),
        std::runtime_error
    );

    EXPECT_THROW(
        creator.create({ "-1", "2" }, 1),
        std::runtime_error
    );

    EXPECT_THROW(
        creator.create({ "0", "2x" }, 1),
        std::runtime_error
    );

    EXPECT_THROW(
        creator.create({ "2", "1" }, 1),
        std::runtime_error
    );
}

//отклоняет обратный порядок границ при прямом создании конвертера
TEST(ReverseTest, RejectsReversedBoundsInConstructor)
{
    EXPECT_THROW(
        ReverseConverter(2, 1),
        std::runtime_error
    );
}