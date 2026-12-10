#include "game_context.h"
#include "projectile.h"
#include "world.h"

#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

    class TrackedProjectile final : public GameObject {
    public:
        TrackedProjectile(const Level& level, Vec2 position, bool& destroyed)
            : projectile_(level, position, 0.0), destroyed_(destroyed)
        {
        }

        ~TrackedProjectile() override { destroyed_ = true; }

        void act(GameContext& context) override
        {
            projectile_.act(context);
        }

    private:
        Projectile projectile_;
        bool& destroyed_;
    };

} // namespace

//перемещает снаряд на расстояние, пропорциональное времени шага
TEST(ProjectileTest, MovesAlongItsDirection)
{
    std::istringstream input("#######\n#.....#\n#######\n");
    const Level level = Level::readScene(input);
    World world;
    auto object = std::make_unique<Projectile>(level, Vec2{ 1.5, 1.5 }, 0.0);
    const Projectile& projectile = *object;
    world.add(std::move(object));

    world.step(0.125);
    EXPECT_DOUBLE_EQ(projectile.position().x, 2.5);
    EXPECT_DOUBLE_EQ(projectile.position().y, 1.5);

    world.step(0.0625);
    EXPECT_DOUBLE_EQ(projectile.position().x, 3.0);
}

//уничтожает снаряд у первой стены, даже если конец шага попадает на пол
TEST(ProjectileTest, CannotCrossWallInOneLongStep)
{
    std::istringstream input("#######\n#..#..#\n#######\n");
    const Level level = Level::readScene(input);
    bool destroyed = false;
    World world;
    world.add(std::make_unique<TrackedProjectile>(level, Vec2{ 1.5, 1.5 }, destroyed));

    world.step(0.5);

    EXPECT_TRUE(destroyed);
}

//удаляет снаряд при выходе за край открытой карты
TEST(ProjectileTest, RemovesProjectileAtMapBoundary)
{
    std::istringstream input("...\n");
    const Level level = Level::readScene(input);
    bool destroyed = false;
    World world;
    world.add(std::make_unique<TrackedProjectile>(level, Vec2{ 1.5, 0.5 }, destroyed));

    world.step(0.25);

    EXPECT_TRUE(destroyed);
}

//отклоняет старт внутри стены и бесконечный угол
TEST(ProjectileTest, RejectsInvalidStart)
{
    std::istringstream input("#####\n#...#\n#####\n");
    const Level level = Level::readScene(input);
    const double infinity = std::numeric_limits<double>::infinity();

    EXPECT_THROW((Projectile{ level, Vec2{0.5, 1.5}, 0.0 }), std::invalid_argument);
    EXPECT_THROW((Projectile{ level, Vec2{1.5, 1.5}, infinity }), std::invalid_argument);
}