#include "level.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

//читает размеры и возвращает символы в указанных клетках
TEST(LevelTest, ReadsRectangularMap)
{
    std::istringstream input("#####\n#PMX#\n#####\n");
    const Level level = Level::read(input);

    EXPECT_EQ(level.width(), 5u);
    EXPECT_EQ(level.height(), 3u);
    EXPECT_TRUE(level.contains(Cell{ 4, 2 }));
    EXPECT_EQ(level.symbolAt(Cell{ 1, 1 }), 'P');
    EXPECT_EQ(level.symbolAt(Cell{ 3, 1 }), 'X');
}

//принимает переносы строк windows и последнюю строку без переноса
TEST(LevelTest, AcceptsWindowsLineEndings)
{
    std::istringstream input("#####\r\n#PMX#\r\n#####");
    const Level level = Level::read(input);

    EXPECT_EQ(level.width(), 5u);
    EXPECT_EQ(level.height(), 3u);
    EXPECT_EQ(level.symbolAt(Cell{ 4, 2 }), '#');
}

//отклоняет обращение к клетке за любой границей карты
TEST(LevelTest, RejectsOutOfBoundsCell)
{
    std::istringstream input("#####\n#PMX#\n#####\n");
    const Level level = Level::read(input);

    EXPECT_THROW(level.symbolAt(Cell{ -1, 0 }), std::out_of_range);
    EXPECT_THROW(level.symbolAt(Cell{ 0, -1 }), std::out_of_range);
    EXPECT_THROW(level.symbolAt(Cell{ 5, 0 }), std::out_of_range);
    EXPECT_THROW(level.symbolAt(Cell{ 0, 3 }), std::out_of_range);
}

//отклоняет пустую карту
TEST(LevelTest, RejectsEmptyMap)
{
    std::istringstream input;
    EXPECT_THROW(Level::read(input), std::runtime_error);
}

//отклоняет строки разной длины
TEST(LevelTest, RejectsUnevenRows)
{
    std::istringstream input("#####\n#PMX#\n####\n");
    EXPECT_THROW(Level::read(input), std::runtime_error);
}

//отклоняет неизвестный символ даже в карте со всеми обязательными объектами
TEST(LevelTest, RejectsUnknownSymbol)
{
    std::istringstream input("######\n#PMX?#\n######\n");
    EXPECT_THROW(Level::read(input), std::runtime_error);
}

//требует ровно одну стартовую клетку
TEST(LevelTest, RequiresExactlyOnePlayer)
{
    std::istringstream missing("######\n#.MX.#\n######\n");
    std::istringstream duplicate("######\n#PMXP#\n######\n");

    EXPECT_THROW(Level::read(missing), std::runtime_error);
    EXPECT_THROW(Level::read(duplicate), std::runtime_error);
}

//требует ровно одну конечную дверь
TEST(LevelTest, RequiresExactlyOneExit)
{
    std::istringstream missing("######\n#PM..#\n######\n");
    std::istringstream duplicate("######\n#PMXX#\n######\n");

    EXPECT_THROW(Level::read(missing), std::runtime_error);
    EXPECT_THROW(Level::read(duplicate), std::runtime_error);
}

//отклоняет уровень без врагов
TEST(LevelTest, RequiresAtLeastOneEnemy)
{
    std::istringstream input("#####\n#P.X#\n#####\n");
    EXPECT_THROW(Level::read(input), std::runtime_error);
}

//читает комнату из стен и пола
TEST(LevelTest, ReadsEmptyRoomForPreview)
{
    std::istringstream input("#####\n#...#\n#####\n");
    const Level level = Level::readScene(input);

    EXPECT_EQ(level.width(), 5u);
    EXPECT_EQ(level.height(), 3u);
    EXPECT_EQ(level.symbolAt(Cell{ 2, 1 }), '.');
}