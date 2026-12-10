#include "world.h"
#include "game_context.h"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <vector>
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

void GameContext::spawn(std::unique_ptr<GameObject> object)
{
    if (!object) {
        throw std::invalid_argument("Cannot spawn a null game object.");
    }

    pendingSpawns_.push_back(std::move(object));
}

void World::step(double deltaSeconds, PlayerAction action)
{
    if (!std::isfinite(deltaSeconds) || deltaSeconds < 0.0) {
        throw std::invalid_argument("Step duration must be finite and nonnegative.");
    }

    GameContext context{ deltaSeconds, action };
    std::vector<std::size_t> pendingRemovals;

    for (std::size_t index = 0; index < objects_.size(); ++index) {
        // Флаг относится только к объекту, который сейчас выполняет act.
        context.removeRequested_ = false;
        objects_[index]->act(context);

        if (context.removeRequested_) {
            pendingRemovals.push_back(index);
        }
    }

    // Переносим новые объекты в конец. Индексы старых объектов сохраняются.
    objects_.insert(
        objects_.end(),
        std::make_move_iterator(context.pendingSpawns_.begin()),
        std::make_move_iterator(context.pendingSpawns_.end())
    );

    // Уничтожаем отмеченные объекты, затем убираем пустые указатели.
    for (const std::size_t index : pendingRemovals) {
        objects_[index].reset();
    }
    objects_.erase(std::remove(objects_.begin(), objects_.end(), nullptr), objects_.end());
}

std::vector<SceneMarker> World::sceneMarkers() const
{
    std::vector<SceneMarker> markers;
    for (const auto& object : objects_) {
        if (const auto marker = object->sceneMarker()) {
            markers.push_back(*marker);
        }
    }
    return markers;
}