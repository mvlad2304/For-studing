#include "game_context.h"
#include "world.h"

#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <stdexcept>
#include <functional>
#include <utility>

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

namespace {

    class ActionObject final : public GameObject {
    public:
        explicit ActionObject(std::function<void(GameContext&)> action)
            : action_(std::move(action))
        {
        }

        void act(GameContext& context) override
        {
            action_(context);
        }

    private:
        std::function<void(GameContext&)> action_;
    };

    class SelfRemovingObject final : public GameObject {
    public:
        explicit SelfRemovingObject(bool& destroyed) : destroyed_(destroyed) {}

        ~SelfRemovingObject() override
        {
            destroyed_ = true;
        }

        void act(GameContext& context) override
        {
            context.removeSelf();
        }

    private:
        bool& destroyed_;
    };

} // namespace

//обновляет новый объект только со следующего шага
TEST(WorldTest, SpawnsObjectsOnNextStep)
{
    int spawnedCalls = 0;
    World world;
    world.add(std::make_unique<ActionObject>([&spawnedCalls](GameContext& context) {
        context.spawn(std::make_unique<CounterObject>(spawnedCalls));
        }));

    world.step(0.1);
    EXPECT_EQ(spawnedCalls, 0);

    world.step(0.1);
    EXPECT_EQ(spawnedCalls, 1);
}

//удаляет объект после вызова act у остальных объектов
TEST(WorldTest, DestroysRemovedObjectsAfterAllObjectsAct)
{
    bool destroyed = false;
    bool observerActed = false;
    World world;
    world.add(std::make_unique<SelfRemovingObject>(destroyed));
    world.add(std::make_unique<ActionObject>([&](GameContext&) {
        observerActed = true;
        EXPECT_FALSE(destroyed);
        }));

    world.step(0.1);

    EXPECT_TRUE(observerActed);
    EXPECT_TRUE(destroyed);
}

//отклоняет запрос создания с пустым указателем
TEST(WorldTest, RejectsNullSpawn)
{
    World world;
    world.add(std::make_unique<ActionObject>([](GameContext& context) {
        context.spawn(nullptr);
        }));

    EXPECT_THROW(world.step(0.1), std::invalid_argument);
}