#include "cli.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

TEST(ParseArgumentsTest, ReadsConfigOutputAndInputs)
{
    const char* argv[] = {
        "sound_processor.exe", "-c", "config.txt", "output.wav",
        "input1.wav", "input 2.wav"
    };

    const CliOptions options = parseArguments(6, argv);
    const std::vector<std::string> expectedInputs = {
        "input1.wav", "input 2.wav"
    };

    EXPECT_EQ(options.configPath, "config.txt");
    EXPECT_EQ(options.outputPath, "output.wav");
    EXPECT_EQ(options.inputPaths, expectedInputs);
}

TEST(ParseArgumentsTest, RejectsMissingInputFile)
{
    const char* argv[] = {
        "sound_processor.exe", "-c", "config.txt", "output.wav"
    };

    EXPECT_THROW(parseArguments(4, argv), std::invalid_argument);
}

TEST(ParseArgumentsTest, RejectsWrongConfigFlag)
{
    const char* argv[] = {
        "sound_processor.exe", "-x", "config.txt", "output.wav", "input1.wav"
    };

    EXPECT_THROW(parseArguments(5, argv), std::invalid_argument);
}