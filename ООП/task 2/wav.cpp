#include "wav.h"

#include <istream>
#include <stdexcept>
#include <string_view>

void readWavHeader(std::istream& input)
{
    char header[12];

    if (!input.read(header, sizeof(header))) {
        throw std::runtime_error("WAV header is incomplete.");
    }

    const std::string_view bytes(header, sizeof(header));

    if (bytes.substr(0, 4) != "RIFF" || bytes.substr(8, 4) != "WAVE") {
        throw std::runtime_error("Expected a RIFF/WAVE file.");
    }
}