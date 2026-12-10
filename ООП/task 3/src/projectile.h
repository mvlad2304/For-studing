#pragma once

#include "game_object.h"
#include "level.h"

class Projectile final : public GameObject {
public:
    Projectile(const Level& level, Vec2 position, double angle);

    Vec2 position() const { return position_; }
    void act(GameContext& context) override;

    std::optional<SceneMarker> sceneMarker() const override
    {
        return SceneMarker{ position_, '*', MarkerShape::Round };
    }

private:
    const Level& level_;
    Vec2 position_;
    Vec2 direction_;
};