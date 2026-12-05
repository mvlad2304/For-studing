#include "game_context.h"
#include "world.h"

#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <stdexcept>

namespace {

    class CounterObject final : public GameObject {
    public:
        explicit CounterObject(int& calls) : calls_(calls) {}

        void act(GameContext&) override
        {
            ++calls_;
        }

    private:
        int& calls_;
    };

    class TimerObject final : public GameObject {
    public:
        explicit TimerObject(double& totalSeconds) : totalSeconds_(totalSeconds) {}

        void act(GameContext& context) override
        {
            totalSeconds_ += context.deltaSeconds;
        }

    private:
        double& totalSeconds_;
    };

} // namespace

//обновляет разные объекты через общий интерфейс и передаёт длительность шага
TEST(WorldTest, UpdatesEveryObjectOnEachStep)
{
    int calls = 0;
    double totalSeconds = 0.0;
    World world;
    world.add(std::make_unique<CounterObject>(calls));
    world.add(std::make_unique<TimerObject>(totalSeconds));

    world.step(0.125);
    EXPECT_EQ(calls, 1);
    EXPECT_DOUBLE_EQ(totalSeconds, 0.125);

    world.step(0.25);
    EXPECT_EQ(calls, 2);
    EXPECT_DOUBLE_EQ(totalSeconds, 0.375);
}

//отклоняет некорректное время до вызова объектов
TEST(WorldTest, RejectsInvalidStepDuration)
{
    int calls = 0;
    World world;
    world.add(std::make_unique<CounterObject>(calls));

    EXPECT_THROW(world.step(-0.1), std::invalid_argument);
    EXPECT_THROW(world.step(std::numeric_limits<double>::infinity()), std::invalid_argument);
    EXPECT_EQ(calls, 0);
}

//отклоняет пустой указатель при добавлении объекта
TEST(WorldTest, RejectsNullObject)
{
    World world;
    EXPECT_THROW(world.add(nullptr), std::invalid_argument);
}