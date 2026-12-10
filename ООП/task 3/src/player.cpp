#include "player.h"
#include "game_context.h"
#include "projectile.h"

#include <memory>

void Player::act(GameContext& context)
{
    constexpr double turnStep = 0.125;

    switch (context.playerAction) {
    case PlayerAction::Fire:
        context.spawn(std::make_unique<Projectile>(
            level_, camera_.position(), camera_.angle()));
        break;
    case PlayerAction::None:
        break;
    case PlayerAction::Forward:
        camera_.walk(level_, WalkDirection::Forward);
        break;
    case PlayerAction::Backward:
        camera_.walk(level_, WalkDirection::Backward);
        break;
    case PlayerAction::TurnLeft:
        camera_.turn(-turnStep);
        break;
    case PlayerAction::TurnRight:
        camera_.turn(turnStep);
        break;
    }
}