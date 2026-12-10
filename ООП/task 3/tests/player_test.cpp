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

//создаёт снаряд по команде и убирает его метку после попадания в стену
TEST(PlayerTest, FiresProjectileUntilItHitsWall)
{
    std::istringstream input("#####\n#...#\n#####\n");
    const Level room = Level::readScene(input);
    World world;
    world.add(std::make_unique<Player>(room, Vec2{1.5, 1.5}));

    EXPECT_TRUE(world.sceneMarkers().empty());
    world.step(0.0, PlayerAction::Fire);

    auto markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_EQ(markers.front().symbol, '*');
    EXPECT_EQ(markers.front().shape, MarkerShape::Round);
    EXPECT_DOUBLE_EQ(markers.front().position.x, 1.5);

    world.step(0.125);
    markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_DOUBLE_EQ(markers.front().position.x, 2.5);

    world.step(0.25);
    EXPECT_TRUE(world.sceneMarkers().empty());
}

//отправляет снаряд по направлению взгляда после поворота игрока
TEST(PlayerTest, FiresInCameraDirection)
{
    std::istringstream input("######\n#....#\n#....#\n#....#\n######\n");
    const Level room = Level::readScene(input);
    World world;
    world.add(std::make_unique<Player>(room, Vec2{2.5, 2.5}));

    world.step(0.0, PlayerAction::TurnRight);
    world.step(0.0, PlayerAction::Fire);
    world.step(0.125);

    const auto markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_NEAR(markers.front().position.x, 3.49220, 0.00001);
    EXPECT_NEAR(markers.front().position.y, 2.62467, 0.00001);
}
