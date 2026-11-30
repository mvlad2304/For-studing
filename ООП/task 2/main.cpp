/*
cmake --build .\out\build\x64-Debug

программа:
.\out\build\x64-Debug\sound_processor.exe -c config.txt output.wav input.wav

тесты:
ctest --test-dir .\out\build\x64-Debug --output-on-failure

если собираешь впервые:
cmake -S . -B .\out\build\x64-Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
*/


#include "application.h"
#include "cli.h"

#include <exception>
#include <iostream>
#include <stdexcept>

/*
1) parseArguments превращает аргументы запуска в CliOptions.
2) runSoundProcessor выполняет обработку.
3) После успешного сохранения выводится путь к результату.
*/
int main(int argc, char* argv[])
{
    try {
        const auto options = parseArguments(argc, argv);

        runSoundProcessor(options);

        std::cout << "Saved: " << options.outputPath << '\n';

        return 0;
    }
    catch (const std::invalid_argument& error) {
        std::cerr << "Error: " << error.what() << '\n';

        std::cerr
            << "Usage: sound_processor -c <config.txt> <output.wav> "
            "<input.wav> [input2.wav ...]\n";

        return 1;
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';

        return 2;
    }
}
/*
код завершения      значение
      0         Обработка и сохранение завершились успешно
      1         Неверные аргументы запуска или запрещённое совпадение выходного пути
      2         Ошибка чтения, обработки или записи
*/