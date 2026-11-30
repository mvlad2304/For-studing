#include "application.h"

#include "config.h"
#include "processor.h"
#include "wav.h"

#include <filesystem>
#include <stdexcept>
#include <vector>

namespace {

    bool sameFile(
        const std::filesystem::path& first,
        const std::filesystem::path& second)
    {
        namespace fs = std::filesystem;

        if (fs::weakly_canonical(first) ==
            fs::weakly_canonical(second)) {
            return true;
        }
        /*
        weakly_canonical приводит пути к нормализованному 
        виду с учётом существующей части пути
        Например, запись с . должна обозначать тот же файл. 
        Выходной файл при этом ещё может не существовать
        */

        return fs::exists(first) &&
            fs::exists(second) &&
            fs::equivalent(first, second);
        //equivalent проверяет, указывают ли пути на один объект файловой системы
    }

}

void runSoundProcessor(const CliOptions& options)
{
    if (options.inputPaths.empty()) {
        throw std::invalid_argument(
            "At least one input file is required."
        );
    }

    const std::filesystem::path outputPath(options.outputPath);
    const std::filesystem::path configPath(options.configPath);

    if (sameFile(outputPath, configPath)) {
        throw std::invalid_argument(
            "Output must not overwrite the config file."
        );
    }

    for (const auto& inputPath : options.inputPaths) {
        if (sameFile(
            outputPath,
            std::filesystem::path(inputPath))) {
            throw std::invalid_argument(
                "Output must not overwrite an input file."
            );
        }
    }

    const auto commands = readConfigFile(configPath);
    //получаем команды

    std::vector<Samples> inputTracks;
    inputTracks.reserve(options.inputPaths.size());
    //создаём список дорожек

    for (const auto& inputPath : options.inputPaths) {
        inputTracks.push_back(
            readWavFile(std::filesystem::path(inputPath))
        );
        //читаем WAV и добавляем его сэмплы в список
    }

    const auto result = processAudio(inputTracks, commands);

    writeWavFile(outputPath, result);
}