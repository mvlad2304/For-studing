#pragma once

struct GameContext;

class GameObject {
public:
	virtual ~GameObject() = default;
	virtual void act(GameContext& context) = 0;
};