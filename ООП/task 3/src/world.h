#pragma once

#include "game_context.h"
#include "game_object.h"

#include <memory>
#include <vector>

class World {
public:
	void add(std::unique_ptr<GameObject> object);
	void step(double deltaSeconds, PlayerAction action = PlayerAction::None);
	std::vector<SceneMarker> sceneMarkers() const;

private:
	std::vector<std::unique_ptr<GameObject>> objects_;
};