#pragma once

#include "camera.h"
#include "game_object.h"

class Player final : public GameObject {
public:
    Player(const Level& level, Vec2 position)
        : level_(level), camera_(position)
    {
    }

    const Camera& camera() const { return camera_; }
    void act(GameContext& context) override;

private:
    const Level& level_;
    Camera camera_;
};