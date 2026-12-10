#include "melee_enemy.h"
#include "player.h"
#include "world.h"

#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

//приближается к игроку без ввода и останавливается на расстоянии атаки
TEST(MeleeEnemyTest, ApproachesAndStopsAtReach)
{
    std::istringstream input("########\n#......#\n########\n");
    const Level room = Level::readScene(input);
    World world;
    auto object = std::make_unique<Player>(room, Vec2{1.5, 1.5});
    const Player& player = *object;
    world.add(std::move(object));
    world.add(std::make_unique<MeleeEnemy>(room, player, Vec2{5.5, 1.5}));

    world.step(1.0);
    auto markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_EQ(markers.front().symbol, 'M');
    EXPECT_DOUBLE_EQ(markers.front().position.x, 4.0);
    EXPECT_DOUBLE_EQ(markers.front().position.y, 1.5);

    world.step(10.0);
    markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_DOUBLE_EQ(markers.front().position.x, 2.25);

    world.step(1.0);
    markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_DOUBLE_EQ(markers.front().position.x, 2.25);
}

//остаётся на месте, когда прямая до игрока пересекает стену
TEST(MeleeEnemyTest, StaysBehindWall)
{
    std::istringstream input("########\n#..#...#\n########\n");
    const Level room = Level::readScene(input);
    World world;
    auto object = std::make_unique<Player>(room, Vec2{1.5, 1.5});
    const Player& player = *object;
    world.add(std::move(object));
    world.add(std::make_unique<MeleeEnemy>(room, player, Vec2{5.5, 1.5}));

    world.step(10.0);

    const auto markers = world.sceneMarkers();
    ASSERT_EQ(markers.size(), 1u);
    EXPECT_DOUBLE_EQ(markers.front().position.x, 5.5);
    EXPECT_DOUBLE_EQ(markers.front().position.y, 1.5);
}

//отклоняет появление внутри стены или за пределами карты
TEST(MeleeEnemyTest, RejectsInvalidStartingCell)
{
    std::istringstream input("#####\n#...#\n#####\n");
    const Level room = Level::readScene(input);
    const Player player(room, Vec2{1.5, 1.5});

    EXPECT_THROW((MeleeEnemy{room, player, Vec2{0.5, 1.5}}), std::invalid_argument);
    EXPECT_THROW((MeleeEnemy{room, player, Vec2{-0.5, 1.5}}), std::invalid_argument);
}
