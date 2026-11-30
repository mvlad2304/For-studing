#include "wav.h"

#include <istream>
#include <stdexcept>
#include <string_view>
#include <vector>
#include <fstream>
#include <limits>
#include <ostream>

namespace {

    std::uint32_t decodeLittleEndian(const char* bytes, int byteCount)
    {
        std::uint32_t value = 0; //собираем число из отдельных байтов
        for (int index = 0; index < byteCount; index++) {
            //unsigned char даёт значение байта от 0 до 255
            const auto byte = static_cast<unsigned char>(bytes[index]);

            //первый байт остаётся на месте, второй сдвигается на 8 бит и тд
            value |= static_cast<std::uint32_t>(byte) << (8 * index);
        }
        return value;
    }

    void skipWavBytes(std::istream& input, std::streamsize count, const std::string& chunkId)
    {
        input.ignore(count); //пробуем пропустить count байтов
        if (input.gcount() != count) { //проверям сколько реально пропустили
            throw std::runtime_error("WAV chunk is incomplete: " + chunkId);
        }
    }

}

std::uint32_t readWavHeader(std::istream& input)
{
    char header[12];

    if (!input.read(header, sizeof(header))) {
        throw std::runtime_error("WAV header is incomplete.");
    }

    const std::string_view bytes(header, sizeof(header));

    if (bytes.substr(0, 4) != "RIFF" || bytes.substr(8, 4) != "WAVE") {
        throw std::runtime_error("Expected a RIFF/WAVE file.");
    }

    const auto riffSize = decodeLittleEndian(header + 4, 4);

    if (riffSize < 4) {
        throw std::runtime_error("RIFF chunk is too small.");
    }

    return riffSize - 4;
}

WavChunkHeader readWavChunkHeader(std::istream& input)
{
    char header[8];

    if (!input.read(header, sizeof(header))) {
        throw std::runtime_error("WAV chunk header is incomplete.");
    }

    return { std::string(header, 4), decodeLittleEndian(header + 4, 4) };
}

namespace {

    WavChunkHeader readBoundedWavChunkHeader(
        std::istream& input, std::uint32_t& remainingBytes)
    {
        constexpr std::uint32_t chunkHeaderBytes = 8;

        if (remainingBytes < chunkHeaderBytes) {
            throw std::runtime_error("WAV chunk header exceeds RIFF size.");
        }

        const auto chunk = readWavChunkHeader(input);
        remainingBytes -= chunkHeaderBytes;

        const auto paddedSize =
            static_cast<std::uint64_t>(chunk.size) + chunk.size % 2;

        if (paddedSize > remainingBytes) {
            throw std::runtime_error("WAV chunk exceeds RIFF size: " + chunk.id);
        }

        remainingBytes -= static_cast<std::uint32_t>(paddedSize);
        return chunk;
    }

}

WavChunkHeader findWavChunk(std::istream& input,
    const std::string& wantedId,
    std::uint32_t& remainingBytes)
/*
1. Читает заголовок очередного блока. Из него получает имя и размер содержимого.
2. Проверяет, помещается ли блок в оставшиеся байты RIFF. Учитывает заголовок, содержимое и байт выравнивания, если он нужен.
3. Если имя совпало, возвращает заголовок. Поток в этот момент стоит на первом байте содержимого найденного блока.
4. Если имя другое, пропускает содержимое и ищет дальше. Если байты RIFF закончились, выбрасывает ошибку.
*/
{
    while (remainingBytes != 0) {
        const auto chunk = readBoundedWavChunkHeader(input, remainingBytes);
        const auto paddedSize =
            static_cast<std::uint64_t>(chunk.size) + chunk.size % 2;

        if (chunk.id == wantedId) {
            return chunk;
        }

        skipWavBytes(input, static_cast<std::streamsize>(paddedSize), chunk.id);
    }

    throw std::runtime_error("WAV chunk not found: " + wantedId);
}

WavFormat readWavFormat(std::istream& input, std::uint32_t chunkSize)
//input уже стоит на первой байте содержимого fmt
//chunkSize - длина этого содержимого из заголовка блока
{
    //основные поля формата PCM занимают 16 байтов
    constexpr std::uint32_t formatBytes = 16;

    //проверка размера из заголовка до чтения содержимого
    if (chunkSize < formatBytes) {
        //иначе чтение 16 байтов может захватить начало следующего блока
        throw std::runtime_error("WAV fmt chunk is too small.");
    }

    char bytes[formatBytes];

    //sizeof(bytes) даёт размер массива. Знак ! проверяет, что чтение не удалось
    if (!input.read(bytes, sizeof(bytes))) {
        throw std::runtime_error("WAV fmt chunk is incomplete.");
    }

    //заполняем поля в порядке, в котором они объявлены в WavFormat.
    const WavFormat format{
         static_cast<std::uint16_t>(decodeLittleEndian(bytes, 2)),      // Байты 0–1 — код формата
         static_cast<std::uint16_t>(decodeLittleEndian(bytes + 2, 2)),  // Байты 2–3 — число каналов
         decodeLittleEndian(bytes + 4, 4),                              // Байты 4–7 — частота в Гц
         static_cast<std::uint16_t>(decodeLittleEndian(bytes + 14, 2))  // Байты 14–15 — биты на сэмпл
    };

    //код 1 означает обычный PCM, а один канал означает моно
    if (format.formatCode != 1 || format.channels != 1 ||
        format.sampleRate != 44100 || format.bitsPerSample != 16) {
        throw std::runtime_error("Expected mono 16-bit PCM at 44100 Hz.");
    }

    const auto byteRate = decodeLittleEndian(bytes + 8, 4);
    const auto blockAlign = decodeLittleEndian(bytes + 12, 2);
    constexpr std::uint32_t expectedBlockAlign = 2;

    if (blockAlign != expectedBlockAlign ||
        byteRate != format.sampleRate * expectedBlockAlign) {
        throw std::runtime_error("WAV byte rate or block alignment is inconsistent.");
    }

    //вычитаем 16 байтов, которые уже прочитали
    //chunkSize % 2 добавляет один байт выравнивания, если размер нечётный
    const auto remainingBytes =
        static_cast<std::streamsize>(chunkSize - formatBytes) + chunkSize % 2;

    //пропускаем остаток, чтобы поток оказался на начале следующего блока
    skipWavBytes(input, remainingBytes, "fmt ");

    //возвращаем вызывающему коду прочитанные и проверенные параметры
    return format;
}

std::vector<std::int16_t> readWavSamples(std::istream& input, std::uint32_t chunkSize)
/*
1. Проверяем размер. На каждый сэмпл нужно два байта, поэтому размер блока должен быть чётным.
2. Читаем по два байта. Если заголовок обещает больше байтов, чем есть в потоке, input.read сообщает об ошибке.
3. Получаем число со знаком. Например, FF FF сначала превращается в 65535. Вычитаем 65536 и получаем -1.
4. Сохраняем результат. push_back добавляет каждый сэмпл в конец вектора в порядке чтения.
*/
{
    constexpr std::uint32_t bytesPerSample = 2;

    if (chunkSize % bytesPerSample != 0) {
        throw std::runtime_error("WAV data size must be even.");
    }

    const std::uint32_t sampleCount = chunkSize / bytesPerSample;
    std::vector<std::int16_t> samples;

    for (std::uint32_t index = 0; index < sampleCount; ++index) {
        char bytes[bytesPerSample];

        if (!input.read(bytes, sizeof(bytes))) {
            throw std::runtime_error("WAV data chunk is incomplete.");
        }

        // Сначала собираем два байта как число от 0 до 65535.
        auto sample = static_cast<std::int32_t>(decodeLittleEndian(bytes, 2));

        // Значения от 32768 до 65535 представляют отрицательные сэмплы.
        if (sample >= 32768) {
            sample -= 65536;
        }

        samples.push_back(static_cast<std::int16_t>(sample));
    }

    return samples;
}

std::vector<std::int16_t> readWav(std::istream& input) 
{ 
    auto remainingBytes = readWavHeader(input);

    const auto formatChunk = findWavChunk(input, "fmt ", remainingBytes);
    readWavFormat(input, formatChunk.size);

    const auto dataChunk = findWavChunk(input, "data", remainingBytes);
    auto samples = readWavSamples(input, dataChunk.size);

    while (remainingBytes != 0) {
        const auto chunk = readBoundedWavChunkHeader(input, remainingBytes);
        const auto paddedSize =
            static_cast<std::uint64_t>(chunk.size) + chunk.size % 2;
        skipWavBytes(input, static_cast<std::streamsize>(paddedSize), chunk.id);
    }

    return samples;
}

std::vector<std::int16_t> readWavFile(const std::filesystem::path& path)
/*
1. Открывает файл в двоичном режиме, чтобы читать его байты как есть.
2. Если файл открыть не удалось, выбрасывает ошибку с его именем.
3. Передаёт открытый поток в readWav. Та проверяет формат и возвращает вектор сэмплов.
   При выходе из readWavFile файл закрывается автоматически.
*/
{
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot open WAV file: " + path.u8string());
    }

    return readWav(input);
}

namespace {

    constexpr std::uint32_t riffOverhead = 36;
    constexpr std::uint32_t bytesPerSample = 2;

    std::uint32_t calculateWavDataSize(std::size_t sampleCount)
    //считает байты сэмплов и проверяет, 
    // что итоговый размер поместится в четырёхбайтовое поле RIFF.
    {
        const auto maxRiffSize = std::numeric_limits<std::uint32_t>::max();

        if (sampleCount > (maxRiffSize - riffOverhead) / bytesPerSample) {
            throw std::runtime_error("WAV is too large for RIFF.");
        }

        return static_cast<std::uint32_t>(sampleCount) * bytesPerSample;
    }

    void writeLittleEndian(std::ostream& output, std::uint32_t value, int byteCount)
    //делает обратное тому, что делала decodeLittleEndian. 
    // Сдвиг вправо выбирает очередной байт, а & 0xFFu оставляет только его. 
    // Например, 1000 записывается как E8 03
    {
        unsigned char bytes[4];

        for (int index = 0; index < byteCount; ++index) {
            bytes[index] = static_cast<unsigned char>((value >> (8 * index)) & 0xFFu);
        }

        if (!output.write(reinterpret_cast<const char*>(bytes), byteCount)) {
            throw std::runtime_error("Cannot write WAV bytes.");
        }
    }

}

void writeWav(std::ostream& output, const std::vector<std::int16_t>& samples)
//сначала пишет заголовки RIFF, fmt  и data, 
// затем записывает каждый сэмпл двумя байтами
{
    const auto dataSize = calculateWavDataSize(samples.size());
    constexpr std::uint32_t sampleRate = 44100;

    output.write("RIFF", 4);
    writeLittleEndian(output, riffOverhead + dataSize, 4);
    output.write("WAVE", 4);

    output.write("fmt ", 4);
    writeLittleEndian(output, 16, 4);                          // Размер fmt.
    writeLittleEndian(output, 1, 2);                           // PCM.
    writeLittleEndian(output, 1, 2);                           // Один канал.
    writeLittleEndian(output, sampleRate, 4);                  // Частота.
    writeLittleEndian(output, sampleRate * bytesPerSample, 4); // Байтов в секунду.
    writeLittleEndian(output, bytesPerSample, 2);              // Байтов в кадре.
    writeLittleEndian(output, 16, 2);                          // Битов в сэмпле.

    output.write("data", 4);
    writeLittleEndian(output, dataSize, 4);

    for (const auto sample : samples) {
        writeLittleEndian(output, static_cast<std::uint16_t>(sample), 2);
    }
}

void writeWavFile(const std::filesystem::path& path,
    const std::vector<std::int16_t>& samples)
    //открывает путь в двоичном режиме
{
    // Проверяем размер до открытия файла, потому что trunc очищает старое содержимое.
    calculateWavDataSize(samples.size());

    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    //std::ios::trunc очищает старый файл, 
    // чтобы после записи короткого WAV в конце не осталось старых данных.
    if (!output) {
        throw std::runtime_error("Cannot open WAV for writing: " + path.u8string());
    }

    writeWav(output, samples);

    output.close();
    if (!output) {
        throw std::runtime_error("Cannot finish writing WAV: " + path.u8string());
    }
}
