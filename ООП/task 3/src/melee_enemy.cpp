#include "melee_enemy.h"

#include "player.h"
#include "raycast.h"
#include "game_context.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

MeleeEnemy::MeleeEnemy(const Level& level, const Player& player, Vec2 position)
	:level_(level), player_(player), position_(position) 
{
    const Cell start = toCell(position_);
    if (!level_.contains(start) || level_.symbolAt(start) == '#') {
        throw std::invalid_argument("Enemy must start on a free cell.");
    }
}

void MeleeEnemy::act(GameContext& context)
{
    constexpr double speed = 1.5;
    constexpr double reach = 0.75;

    const Vec2 target = player_.camera().position();
    const Vec2 offset{ target.x - position_.x, target.y - position_.y };
    const double distance = std::hypot(offset.x, offset.y);
    if (distance <= reach) {
        return;
    }

    const Vec2 direction{ offset.x / distance, offset.y / distance };
    const GridHit obstacle = traceGrid(level_, position_, toCell(position_), direction);
    if (obstacle.distance <= distance) {
        return;
    }

    const double advanse = std::min(speed * context.deltaSeconds, distance - reach);
    position_.x += direction.x * advanse;
    position_.y += direction.y * advanse;
}
