#include "application.h"
#include "wav.h"

#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

class ApplicationTest : public ::testing::Test {
protected:
    fs::path tempRoot_;
    fs::path folder_;
    bool ownsDirectory_ = false;

    void SetUp() override
    {
        tempRoot_ = fs::canonical(fs::temp_directory_path());

        const auto stamp =
            std::chrono::steady_clock::now()
            .time_since_epoch()
            .count();

        folder_ = tempRoot_ /
            ("sound-application-test-" + std::to_string(stamp));

        ownsDirectory_ = fs::create_directory(folder_);
        ASSERT_TRUE(ownsDirectory_);

        writeWavFile(file("input1.wav"), { 1000, 2000, 3000 });
        writeWavFile(file("input2.wav"), { 4000, 6000, 8000 });
        writeConfig("");
    }

    void TearDown() override
    {
        if (ownsDirectory_ && folder_.parent_path() == tempRoot_) {
            std::error_code error;
            fs::remove_all(folder_, error);
        }
    }

    fs::path file(const char* name) const
    {
        return folder_ / name;
    }

    void writeConfig(const std::string& text)
    {
        std::ofstream output(file("config.txt"));

        if (!(output << text)) {
            throw std::runtime_error("Cannot write test config.");
        }
    }

    CliOptions options() const
    {
        return {
            file("config.txt").string(),
            file("output.wav").string(),
            {
                file("input1.wav").string(),
                file("input2.wav").string()
            }
        };
    }
};

//обрабатывает файлы и перезаписывает прежний выход без изменения входов
TEST_F(ApplicationTest, ProcessesFilesAndOverwritesOutput)
{
    writeConfig(
        "mute 0 1\n"
        "mix $2 0\n"
        "reverse 0 1\n"
    );

    writeWavFile(file("output.wav"), { 7, 8, 9, 10, 11 });

    runSoundProcessor(options());

    const std::vector<std::int16_t> expected{ 4000, 3000, 2000 };
    const std::vector<std::int16_t> first{ 1000, 2000, 3000 };
    const std::vector<std::int16_t> second{ 4000, 6000, 8000 };

    EXPECT_EQ(readWavFile(file("output.wav")), expected);
    EXPECT_EQ(fs::file_size(file("output.wav")), 50u);

    EXPECT_EQ(readWavFile(file("input1.wav")), first);
    EXPECT_EQ(readWavFile(file("input2.wav")), second);
}

//сохраняет первую дорожку при пустом конфиге
TEST_F(ApplicationTest, CopiesFirstInputForEmptyConfig)
{
    runSoundProcessor(options());

    const std::vector<std::int16_t> expected{ 1000, 2000, 3000 };

    EXPECT_EQ(readWavFile(file("output.wav")), expected);
}

//запрещает выход поверх любого входа, включая путь с точкой
TEST_F(ApplicationTest, RejectsOutputMatchingAnyInput)
{
    for (const char* name : { "input1.wav", "input2.wav" }) {
        auto arguments = options();
        arguments.outputPath = (folder_ / "." / name).string();

        EXPECT_THROW(
            runSoundProcessor(arguments),
            std::invalid_argument
        );
    }

    const std::vector<std::int16_t> first{ 1000, 2000, 3000 };
    const std::vector<std::int16_t> second{ 4000, 6000, 8000 };

    EXPECT_EQ(readWavFile(file("input1.wav")), first);
    EXPECT_EQ(readWavFile(file("input2.wav")), second);
}

//распознаёт другой путь к тому же входному файлу через жёсткую ссылку
TEST_F(ApplicationTest, RejectsOutputHardLinkToInput)
{
    fs::create_hard_link(
        file("input2.wav"),
        file("output.wav")
    );

    EXPECT_THROW(
        runSoundProcessor(options()),
        std::invalid_argument
    );

    const std::vector<std::int16_t> expected{ 4000, 6000, 8000 };

    EXPECT_EQ(readWavFile(file("input2.wav")), expected);
}

//запрещает запись WAV поверх файла конфига
TEST_F(ApplicationTest, RejectsOutputMatchingConfig)
{
    auto arguments = options();
    arguments.outputPath = arguments.configPath;

    EXPECT_THROW(
        runSoundProcessor(arguments),
        std::invalid_argument
    );

    EXPECT_EQ(fs::file_size(file("config.txt")), 0u);
}

//сохраняет существующий выход при ошибке команды
TEST_F(ApplicationTest, PreservesOutputWhenCommandFails)
{
    writeConfig("unknown\n");
    writeWavFile(file("output.wav"), { 7, 8, 9 });

    EXPECT_THROW(
        runSoundProcessor(options()),
        std::runtime_error
    );

    const std::vector<std::int16_t> expected{ 7, 8, 9 };

    EXPECT_EQ(readWavFile(file("output.wav")), expected);
}

//сообщает об отсутствующем конфиге и не создаёт выход
TEST_F(ApplicationTest, RejectsMissingConfig)
{
    fs::remove(file("config.txt"));

    EXPECT_THROW(
        runSoundProcessor(options()),
        std::runtime_error
    );

    EXPECT_FALSE(fs::exists(file("output.wav")));
}

//сохраняет существующий выход, если один из входных файлов отсутствует
TEST_F(ApplicationTest, PreservesOutputWhenInputIsMissing)
{
    fs::remove(file("input2.wav"));
    writeWavFile(file("output.wav"), { 7, 8, 9 });

    EXPECT_THROW(
        runSoundProcessor(options()),
        std::runtime_error
    );

    const std::vector<std::int16_t> expected{ 7, 8, 9 };

    EXPECT_EQ(readWavFile(file("output.wav")), expected);
}