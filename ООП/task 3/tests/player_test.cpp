#include "player.h"
#include "world.h"

#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <utility>

//передаёт команду ходьбы игроку через шаг мира
TEST(PlayerTest, WalksOnWorldCommand)
{
    std::istringstream input("####\n#..#\n####\n");
    const Level room = Level::readScene(input);
    World world;
    auto object = std::make_unique<Player>(room, Vec2{ 1.5, 1.5 });
    const Player& player = *object;
    world.add(std::move(object));

    world.step(0.0, PlayerAction::Forward);
    EXPECT_DOUBLE_EQ(player.camera().position().x, 1.75);

    world.step(0.0);
    EXPECT_DOUBLE_EQ(player.camera().position().x, 1.75);

    world.step(0.0, PlayerAction::Backward);
    EXPECT_DOUBLE_EQ(player.camera().position().x, 1.5);
}

//передаёт игроку команды поворота в обе стороны
TEST(PlayerTest, TurnsOnWorldCommand)
{
    std::istringstream input("####\n#..#\n####\n");
    const Level room = Level::readScene(input);
    World world;
    auto object = std::make_unique<Player>(room, Vec2{ 1.5, 1.5 });
    const Player& player = *object;
    world.add(std::move(object));

    world.step(0.0, PlayerAction::TurnRight);
    EXPECT_DOUBLE_EQ(player.camera().angle(), 0.125);

    world.step(0.0, PlayerAction::TurnLeft);
    EXPECT_DOUBLE_EQ(player.camera().angle(), 0.0);
}