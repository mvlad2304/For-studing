/*
cmake --build .\out\build\x64-Debug

программа:
.\out\build\x64-Debug\mini_doom.exe

тесты:
ctest --test-dir .\out\build\x64-Debug --output-on-failure

если собираешь впервые:
cmake -S . -B .\out\build\x64-Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
*/

#include "camera.h"
#include "level.h"
#include "renderer.h"
#include "player.h"
#include "world.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <memory>
#include <utility>
#include <vector>
#include <cstddef>

#ifdef _WIN32
#include <cctype>
#include <conio.h>
#include <windows.h>
#endif

namespace {

    void printFrame(const Level& room, const Camera& camera)
    {
        static const std::vector<SceneMarker> markers{
            {{5.0, 2.5}, '@'}
        };

        auto frame = renderScene(room, camera.position(), camera.angle(), 96, 30, markers);
        const auto minimap = renderMinimap(room, camera.position(), camera.angle(), markers);

        constexpr std::size_t top = 1;
        const std::size_t mapWidth = minimap.front().size();
        const std::size_t framedWidth = mapWidth + 2;
        const std::size_t left = frame.front().size() - framedWidth - 1;

        const std::string horizontalBorder = '|' + std::string(mapWidth, '-') + '|';

        frame[top].replace(left, framedWidth, horizontalBorder);
        for (std::size_t row = 0; row < minimap.size(); ++row) {
            frame[top + row + 1].replace(left, framedWidth, '|' + minimap[row] + '|');
        }
        frame[top + minimap.size() + 1].replace(left, framedWidth, horizontalBorder);

        for (const auto& row : frame) {
            std::cout << row << '\n';
        }
    }

#ifdef _WIN32
    class ConsoleScreen {
    public:
        ConsoleScreen() : output_(GetStdHandle(STD_OUTPUT_HANDLE))
        {
            DWORD inputMode = 0;
            active_ = GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &inputMode)
                && GetConsoleMode(output_, &oldMode_)
                && SetConsoleMode(
                    output_, oldMode_ | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
            if (active_) {
                std::cout << "\x1b[?1049h";
            }
        }

        ~ConsoleScreen()
        {
            if (active_) {
                std::cout << "\x1b[?1049l" << std::flush;
                SetConsoleMode(output_, oldMode_);
            }
        }

        bool active() const { return active_; }

    private:
        HANDLE output_;
        DWORD oldMode_ = 0;
        bool active_ = false;
    };
#endif

    void runRoom(const Level& room)
    {
        World world;
        auto object = std::make_unique<Player>(room, Vec2{ 2.5, 2.5 });
        const Player& player = *object;
        world.add(std::move(object));

#ifdef _WIN32
        const ConsoleScreen screen;
        if (screen.active()) {
            for (;;) {
                std::cout << "\x1b[H";
                printFrame(room, player.camera());
                std::cout << "W/S Move   A/D Turn   Q Quit" << std::flush;

                const int key = _getch();
                if (key == 0 || key == 224) {
                    _getch();
                    continue;
                }

                PlayerAction action = PlayerAction::None;
                switch (std::tolower(static_cast<unsigned char>(key))) {
                case 'w':
                    action = PlayerAction::Forward;
                    break;
                case 's':
                    action = PlayerAction::Backward;
                    break;
                case 'a':
                    action = PlayerAction::TurnLeft;
                    break;
                case 'd':
                    action = PlayerAction::TurnRight;
                    break;
                case 'q':
                    return;
                }

                world.step(0.0, action);
            }
        }
#endif

        printFrame(room, player.camera());
    }

} // namespace

int main(int argc, char* argv[])
{
    if (argc > 2) {
        std::cerr << "Usage: mini_doom [map-file]\n";
        return 1;
    }

    if (argc == 1) {
        std::istringstream input(
            "##########\n"
            "#........#\n"
            "#........#\n"
            "#........#\n"
            "##########\n"
        );

        const Level room = Level::readScene(input);
        runRoom(room);
        return 0;
    }

    const char* path = argv[1];


    std::ifstream input(path);
    if (!input) {
        std::cerr << "Cannot open map: " << path << '\n';
        return 1;
    }

    try {
        const Level level = Level::read(input);
        std::cout << "Map loaded: " << level.width() << " x " << level.height() << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << "Invalid map (" << path << "): " << error.what() << '\n';
        return 1;
    }

    return 0;
}
