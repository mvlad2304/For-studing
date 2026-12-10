#pragma once

#include "game_object.h"

#include <memory>
#include <vector>

enum class PlayerAction {
    None,
    Forward,
    Backward,
    TurnLeft,
    TurnRight,
    Fire
};

struct GameContext {
    GameContext(double seconds, PlayerAction action = PlayerAction::None)
        : deltaSeconds(seconds), playerAction(action)
    {
    }

    const double deltaSeconds;
    const PlayerAction playerAction;

    void spawn(std::unique_ptr<GameObject> object);

    void removeSelf() noexcept
    {
        removeRequested_ = true;
    }

private:
    // World применяет запросы, накопленные за шаг.
    friend class World;

    std::vector<std::unique_ptr<GameObject>> pendingSpawns_;
    bool removeRequested_ = false;
};