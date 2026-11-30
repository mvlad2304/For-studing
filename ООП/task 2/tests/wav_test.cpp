#include "wav.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

//вызывает обе функции по очереди
TEST(WavChunkHeaderTest, ReadsFmtHeaderAndStopsAtPayload)
{
    std::istringstream input{
        std::string("RIFF\x24\0\0\0" "WAVE" "fmt \x10\0\0\0" "\x01", 21)
    };

    readWavHeader(input);//считывает первые 12 байт
    const WavChunkHeader chunk = readWavChunkHeader(input);//считывает следующие 8

    EXPECT_EQ(chunk.id, "fmt ");
    EXPECT_EQ(chunk.size, 16u);
    EXPECT_EQ(input.peek(), 1);//проверка что мы стоим на 1-ом байте содержимого блока
}

TEST(WavChunkHeaderTest, ReadsLittleEndianSize)
{
    std::istringstream input{ std::string("data\x80\x01\0\0", 8) };

    EXPECT_EQ(readWavChunkHeader(input).size, 384u);
}

TEST(WavChunkHeaderTest, RejectsShortHeader)
{
    std::istringstream input{ "fmt " };

    EXPECT_THROW(readWavChunkHeader(input), std::runtime_error);
}

//abc — три байта внутри JUNK, а \0 после них — байт выравнивания. После поиска peek() видит 1, то есть первый байт содержимого fmt
TEST(WavChunkSearchTest, SkipsOddSizedBlockBeforeFmt)
{
    std::uint32_t remainingBytes = 36;
    std::istringstream input{
        std::string("JUNK\x03\0\0\0" "abc\0" "fmt \x10\0\0\0" "\x01", 21)
    };

    const WavChunkHeader chunk = findWavChunk(input, "fmt ", remainingBytes);

    EXPECT_EQ(chunk.id, "fmt ");
    EXPECT_EQ(chunk.size, 16u);
    EXPECT_EQ(input.peek(), 1);
}

//поток заканчивается после JUNK, и поиск должен сообщить об ошибке.
TEST(WavChunkSearchTest, RejectsMissingFmt)
{
    std::uint32_t remainingBytes = 8;

    std::istringstream input{ std::string("JUNK\0\0\0\0", 8) };

    EXPECT_THROW(findWavChunk(input, "fmt ", remainingBytes), std::runtime_error);
}

namespace {

    const std::string monoPcmFormat(
        "\x01\0"         // PCM
        "\x01\0"         // Один канал
        "\x44\xAC\0\0"   // 44100 Гц
        "\x88\x58\x01\0" // 88200 байтов в секунду
        "\x02\0"         // Два байта на кадр
        "\x10\0",        // 16 бит на сэмпл
        16
    );

}  // namespace

TEST(WavFormatTest, ReadsMonoPcmAndSkipsExtraBytes)
/*
Cкладываем 16 основных байтов + 2 дополнительных байта. 
После чтения всех 18 peek() должен увидеть 'd' — начало следующего блока data
*/
{
    std::istringstream input{ monoPcmFormat + std::string("\0\0", 2) + "data" };

    const WavFormat format = readWavFormat(input, 18);

    EXPECT_EQ(format.formatCode, 1u);
    EXPECT_EQ(format.channels, 1u);
    EXPECT_EQ(format.sampleRate, 44100u);
    EXPECT_EQ(format.bitsPerSample, 16u);
    EXPECT_EQ(input.peek(), 'd');
}

TEST(WavFormatTest, RejectsStereo)
{
    std::string stereoFormat = monoPcmFormat;
    stereoFormat[2] = '\x02';
    std::istringstream input{ stereoFormat };

    EXPECT_THROW(readWavFormat(input, 16), std::runtime_error);
}

TEST(WavFormatTest, RejectsUndersizedFmtChunk)
{
    std::istringstream input{ monoPcmFormat };

    EXPECT_THROW(readWavFormat(input, 14), std::runtime_error);
}

TEST(WavFormatTest, RejectsTruncatedFmtData)
{
    std::istringstream input{ monoPcmFormat.substr(0, 10) };

    EXPECT_THROW(readWavFormat(input, 16), std::runtime_error);
}

//читает знаковые сэмплы и останавливается перед следующим блоком
TEST(WavSamplesTest, ReadsSignedSamplesAndStopsAtNextChunk)
{
    std::istringstream input{
        std::string("\0\0" "\xE8\x03" "\xFF\x7F" "\0\x80" "\xFF\xFF", 10) + "LIST"
    };

    const std::vector<std::int16_t> expected{ 0, 1000, 32767, -32768, -1 };

    EXPECT_EQ(readWavSamples(input, 10), expected);
    EXPECT_EQ(input.peek(), 'L');
}

//отклоняет нечётный размер блока data
TEST(WavSamplesTest, RejectsOddDataSize)
{
    std::istringstream input{ "abc" };

    EXPECT_THROW(readWavSamples(input, 3), std::runtime_error);
}

//сообщает об ошибке, если поток закончился раньше заявленного размера
TEST(WavSamplesTest, RejectsTruncatedData)
{
    std::istringstream input{ std::string("\x01\0", 2) };

    EXPECT_THROW(readWavSamples(input, 4), std::runtime_error);
}

namespace {

    std::string makeTestWav()
    {
        return std::string("RIFF\x28\0\0\0" "WAVE" "fmt \x10\0\0\0", 20)
            + monoPcmFormat
            + std::string("data\x04\0\0\0" "\xE8\x03\x18\xFC", 12);
    }

}  // namespace

//читает целый WAV и возвращает два сэмпла со знаком
TEST(WavReaderTest, ReadsCompleteWave)
{
    std::istringstream input{ makeTestWav() };
    const std::vector<std::int16_t> expected{ 1000, -1000 };

    EXPECT_EQ(readWav(input), expected);
}

//отклоняет блок data, который выходит за объявленную границу RIFF
TEST(WavReaderTest, RejectsChunkBeyondRiff)
{
    std::string wav = makeTestWav();
    wav[4] = '\x24';
    std::istringstream input{ wav };

    EXPECT_THROW(readWav(input), std::runtime_error);
}

//сообщает об ошибке, если поток закончился раньше заявленного размера RIFF
TEST(WavReaderTest, RejectsTruncatedRiff)
{
    std::string wav = makeTestWav();
    wav[4] = '\x2A';
    std::istringstream input{ wav };

    EXPECT_THROW(readWav(input), std::runtime_error);
}

//отклоняет частоту 109636 Гц, у которой младшие два байта совпадают с 44100 Гц
TEST(WavFormatTest, RejectsSampleRateThatNeedsAllFourBytes)
{
    std::string formatBytes = monoPcmFormat;
    formatBytes[6] = '\x01';
    std::istringstream input{ formatBytes };

    EXPECT_THROW(readWavFormat(input, 16), std::runtime_error);
}

//проверяет заголовки WAV и порядок байтов на известном примере
TEST(WavWriterTest, WritesExpectedBytes)
{
    std::ostringstream output;

    writeWav(output, { 1000, -1000 });

    EXPECT_EQ(output.str(), makeTestWav());
}

//проверяет, что после записи и чтения сохраняются все сэмплы
TEST(WavWriterTest, PreservesSamplesAfterReadingBack)
{
    const std::vector<std::int16_t> samples{ 0, 32767, -32768, -1 };
    std::ostringstream output;

    writeWav(output, samples);

    std::istringstream input{ output.str() };
    EXPECT_EQ(readWav(input), samples);
}

//сообщает об ошибке, если запись в поток невозможна
TEST(WavWriterTest, RejectsFailedOutputStream)
{
    std::ostringstream output;
    output.setstate(std::ios::badbit);

    EXPECT_THROW(writeWav(output, { 1000 }), std::runtime_error);
}

//отклоняет скорость потока, не соответствующую формату сэмплов
TEST(WavFormatTest, RejectsInconsistentByteRate)
{
    std::string formatBytes = monoPcmFormat;
    formatBytes[8] = '\0';
    std::istringstream input{ formatBytes };

    EXPECT_THROW(readWavFormat(input, 16), std::runtime_error);
}

//отклоняет размер кадра, не соответствующий моно 16 бит
TEST(WavFormatTest, RejectsInconsistentBlockAlignment)
{
    std::string formatBytes = monoPcmFormat;
    formatBytes[12] = '\x04';
    std::istringstream input{ formatBytes };

    EXPECT_THROW(readWavFormat(input, 16), std::runtime_error);
}

//отклоняет неполный заголовок блока после сэмплов
TEST(WavReaderTest, RejectsShortTrailingChunkHeader)
{
    std::string wav = makeTestWav();
    wav[4] = '\x2C';
    wav += "JUNK";
    std::istringstream input{ wav };

    EXPECT_THROW(readWav(input), std::runtime_error);
}

//отклоняет блок после data, содержимое которого выходит за границу RIFF
TEST(WavReaderTest, RejectsTrailingChunkBeyondRiff)
{
    std::string wav = makeTestWav();
    wav[4] = '\x30';
    wav += std::string("JUNK\x02\0\0\0", 8);
    std::istringstream input{ wav };

    EXPECT_THROW(readWav(input), std::runtime_error);
}

//пропускает корректный нечётный блок после data вместе с выравниванием
TEST(WavReaderTest, ReadsWaveWithTrailingPaddedChunk)
{
    std::string wav = makeTestWav();
    wav[4] = '\x34';
    wav += std::string("JUNK\x03\0\0\0" "abc\0", 12);
    std::istringstream input{ wav };
    const std::vector<std::int16_t> expected{ 1000, -1000 };

    EXPECT_EQ(readWav(input), expected);
    EXPECT_EQ(input.peek(), std::char_traits<char>::eof());
}
