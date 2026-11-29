#include "config.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

//читает команды по порядку, сохраняет номера строк и пропускает комментарии
TEST(ConfigTest, ReadsCommandsInOrder)
{
    std::istringstream input{
        "# config\n"
        "mute 0 30\n"
        "\n"
        "\tmix $2 10 # add second input\n"
    };

    const auto commands = readConfig(input);

    ASSERT_EQ(commands.size(), 2u);
    const std::vector<std::string> muteArguments{ "0", "30" };
    const std::vector<std::string> mixArguments{ "$2", "10" };

    EXPECT_EQ(commands[0].name, "mute");
    EXPECT_EQ(commands[0].arguments, muteArguments);
    EXPECT_EQ(commands[0].lineNumber, 2u);
    EXPECT_EQ(commands[1].name, "mix");
    EXPECT_EQ(commands[1].arguments, mixArguments);
    EXPECT_EQ(commands[1].lineNumber, 4u);
}

//сообщает об ошибке, если поток конфига невозможно прочитать
TEST(ConfigTest, RejectsFailedInputStream)
{
    std::istringstream input{ "mute 0 30" };
    input.setstate(std::ios::badbit);

    EXPECT_THROW(readConfig(input), std::runtime_error);
}

//превращает номер файла из конфига в индекс вектора
TEST(ConfigTest, ConvertsInputReferenceToIndex)
{
    EXPECT_EQ(parseInputReference("$1", 2), 0u);
    EXPECT_EQ(parseInputReference("$2", 2), 1u);
    EXPECT_EQ(parseInputReference("$12", 12), 11u);
}

//отклоняет ссылки без знака $, с нулём или с лишними символами
TEST(ConfigTest, RejectsMalformedInputReference)
{
    EXPECT_THROW(parseInputReference("2", 2), std::runtime_error);
    EXPECT_THROW(parseInputReference("$", 2), std::runtime_error);
    EXPECT_THROW(parseInputReference("$0", 2), std::runtime_error);
    EXPECT_THROW(parseInputReference("$-1", 2), std::runtime_error);
    EXPECT_THROW(parseInputReference("$2x", 2), std::runtime_error);
}

//отклоняет ссылку на номер файла, которого нет среди входных
TEST(ConfigTest, RejectsReferenceBeyondInputs)
{
    EXPECT_THROW(parseInputReference("$3", 2), std::runtime_error);
}