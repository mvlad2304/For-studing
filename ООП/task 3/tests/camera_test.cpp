#include "camera.h"

#include <gtest/gtest.h>
#include <cmath>
#include <sstream>

//ходит вперёд и назад на четверть клетки
TEST(CameraTest, WalksForwardAndBackward)
{
    std::istringstream input("####\n#..#\n####\n");
    const Level room = Level::readScene(input);
    Camera camera({ 1.5, 1.5 });

    camera.walk(room, WalkDirection::Forward);
    EXPECT_DOUBLE_EQ(camera.position().x, 1.75);

    camera.walk(room, WalkDirection::Backward);
    EXPECT_DOUBLE_EQ(camera.position().x, 1.5);
    EXPECT_DOUBLE_EQ(camera.position().y, 1.5);
}

//движется по новому направлению после поворота
TEST(CameraTest, WalksInNewDirectionAfterTurning)
{
    std::istringstream input("####\n#..#\n#..#\n####\n");
    const Level room = Level::readScene(input);
    Camera camera({ 1.5, 1.5 });

    camera.turn(std::acos(0.0));
    camera.walk(room, WalkDirection::Forward);

    EXPECT_DOUBLE_EQ(camera.angle(), std::acos(0.0));
    EXPECT_DOUBLE_EQ(camera.position().x, 1.5);
    EXPECT_DOUBLE_EQ(camera.position().y, 1.75);
}

//останавливается перед стеной
TEST(CameraTest, StopsAtWall)
{
    std::istringstream input("#####\n#.#.#\n#####\n");
    const Level room = Level::readScene(input);
    Camera camera({ 1.625, 1.5 });

    camera.walk(room, WalkDirection::Forward);
    camera.walk(room, WalkDirection::Forward);

    EXPECT_DOUBLE_EQ(camera.position().x, 1.875);
}

//скользит вдоль стены при движении наискосок
TEST(CameraTest, SlidesAlongWall)
{
    std::istringstream input("#####\n#.#.#\n#...#\n#####\n");
    const Level room = Level::readScene(input);
    Camera camera({ 1.875, 1.5 });

    camera.turn(std::acos(0.0) / 2.0);
    camera.walk(room, WalkDirection::Forward);

    EXPECT_DOUBLE_EQ(camera.position().x, 1.875);
    EXPECT_GT(camera.position().y, 1.5);
}

//останавливается у открытого края карты
TEST(CameraTest, StaysInsideOpenMap)
{
    std::istringstream input("...\n...\n");
    const Level room = Level::readScene(input);
    Camera camera({ 0.125, 1.5 });

    camera.walk(room, WalkDirection::Backward);
    EXPECT_DOUBLE_EQ(camera.position().x, 0.125);

    camera.walk(room, WalkDirection::Forward);
    EXPECT_DOUBLE_EQ(camera.position().x, 0.375);
}