#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>
#include <filesystem>

//хранит результат чтения
struct WavChunkHeader {
	std::string id;
	std::uint32_t size;
};

std::uint32_t readWavHeader(std::istream& input);
WavChunkHeader readWavChunkHeader(std::istream& input);
WavChunkHeader findWavChunk(std::istream& input, 
							const std::string& wantedId, 
							std::uint32_t& remaingBytes);

struct WavFormat {
	std::uint16_t formatCode;
	std::uint16_t channels;
	std::uint32_t sampleRate;
	std::uint16_t bitsPerSample;
};

WavFormat readWavFormat(std::istream& input, std::uint32_t shunkSize);

std::vector<std::int16_t> readWavSamples(std::istream&, std::uint32_t);

std::vector<std::int16_t> readWav(std::istream& input);

std::vector<std::int16_t> readWavFile(const std::filesystem::path& path);

void writeWav(std::ostream& output, const std::vector<std::int16_t>& samples); //пишет в поток

void writeWavFile(const std::filesystem::path& path,
	const std::vector<std::int16_t>& samples); //открывает файл и передаёт поток в writeWav