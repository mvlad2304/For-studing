#include "world.h"
#include "game_context.h"

#include <cmath>
#include <stdexcept>
#include <utility>

void World::add(std::unique_ptr<GameObject> object)
{
	if (!object) {
		throw std::invalid_argument("Cannot add a null game object. ");
	}

	objects_.push_back(std::move(object));
}

void World::step(double deltaSeconds)
{
    if (!std::isfinite(deltaSeconds) || deltaSeconds < 0.0) {
        throw std::invalid_argument("Step duration must be finite and nonnegative.");
    }

    GameContext context{ deltaSeconds };
    for (const auto& object : objects_) {
        object->act(context);
    }
}