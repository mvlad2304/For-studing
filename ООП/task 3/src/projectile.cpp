#include "projectile.h"

#include "game_context.h"
#include "raycast.h"

#include <cmath>
#include <stdexcept>

Projectile::Projectile(const Level& level, Vec2 position, double angle)
    : level_(level), position_(position), direction_{}
{
    if (!std::isfinite(angle)) {
        throw std::invalid_argument("Progectile angle must be finite");
    }

    const Cell start = toCell(position_);
    if (!level_.contains(start) || level_.symbolAt(start) == '#') {
        throw std::invalid_argument("Projectile must start inside map and outside wall");
    }

    direction_ = { std::cos(angle), std::sin(angle) };
}

void Projectile::act(GameContext& context)
{
    constexpr double speed = 8.0;
    const double distance = speed * context.deltaSeconds;
    if (distance == 0.0) {
        return;
    }

    const GridHit hit = traceGrid(level_, position_, toCell(position_), direction_);
    if (distance >= hit.distance) {
        context.removeSelf();
        return;
    }

    position_.x += distance * direction_.x;
    position_.y += distance * direction_.y;
}