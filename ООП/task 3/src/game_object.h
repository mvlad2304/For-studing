#pragma once

#include "scene_marker.h"

#include <optional>

struct GameContext;

class GameObject {
public:
    virtual ~GameObject() = default;
    virtual void act(GameContext& context) = 0;

    virtual std::optional<SceneMarker> sceneMarker() const
    {
        return std::nullopt;
    }
};