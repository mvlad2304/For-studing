#pragma once

#include "game_object.h"
#include "level.h"

class Player;

class MeleeEnemy final : public GameObject {
public:
	MeleeEnemy(const Level& level, const Player& player, Vec2 position);

	void act(GameContext& context) override;

	std::optional<SceneMarker> sceneMarker() const override
	{
		return SceneMarker{ position_, 'M' };
	}

private:
	const Level& level_;
	const Player& player_;
	Vec2 position_;
};