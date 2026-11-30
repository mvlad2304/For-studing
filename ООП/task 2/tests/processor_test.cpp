#include "processor.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <vector>

//возвращает отдельную копию первой дорожки при пустом конфиге
TEST(ProcessorTest, CopiesFirstTrackForEmptyConfig)
{
    const std::vector<Samples> inputTracks{
        {1000, -2000},
        {9000}
    };

    Samples result = processAudio(inputTracks, {});

    const Samples expected{ 1000, -2000 };

    ASSERT_EQ(result, expected);

    result[0] = 7;

    EXPECT_EQ(inputTracks[0], expected);
}

//выполняет mute, mix и reverse по порядку и сохраняет исходные дорожки
TEST(ProcessorTest, AppliesAllConvertersInConfigOrder)
{
    std::istringstream config{
        "mute 0 1\n"
        "mix $2 0\n"
        "reverse 0 1\n"
    };

    const auto commands = readConfig(config);

    const std::vector<Samples> inputTracks{
        {1000, 2000, 3000},
        {4000, 6000, 8000}
    };

    const Samples result = processAudio(inputTracks, commands);
    const Samples expected{ 4000, 3000, 2000 };

    EXPECT_EQ(result, expected);

    const std::vector<Samples> expectedInputs{
        {1000, 2000, 3000},
        {4000, 6000, 8000}
    };

    EXPECT_EQ(inputTracks, expectedInputs);
}

//берёт для mix исходную первую дорожку даже после её заглушения в результате
TEST(ProcessorTest, MixesFromOriginalFirstTrack)
{
    const std::vector<Samples> inputTracks{
        {1000, -2000}
    };

    const std::vector<ConfigCommand> commands{
        {"mute", {"0", "1"}, 1},
        {"mix", {"$1", "0"}, 2}
    };

    const Samples result = processAudio(inputTracks, commands);
    const Samples expected{ 500, -1000 };

    EXPECT_EQ(result, expected);
}

//сообщает об отсутствии входных дорожек
TEST(ProcessorTest, RejectsMissingInputs)
{
    EXPECT_THROW(
        processAudio({}, {}),
        std::runtime_error
    );
}

//сообщает о неизвестной команде конфига
TEST(ProcessorTest, RejectsUnknownCommand)
{
    const std::vector<Samples> inputTracks{ {1000} };

    const std::vector<ConfigCommand> commands{
        {"unknown", {}, 3}
    };

    EXPECT_THROW(
        processAudio(inputTracks, commands),
        std::runtime_error
    );
}

//передаёт ошибку неверных аргументов конвертера вызывающему коду
TEST(ProcessorTest, RejectsInvalidConverterArguments)
{
    const std::vector<Samples> inputTracks{ {1000} };

    const std::vector<ConfigCommand> commands{
        {"reverse", {"2", "1"}, 4}
    };

    EXPECT_THROW(
        processAudio(inputTracks, commands),
        std::runtime_error
    );
}