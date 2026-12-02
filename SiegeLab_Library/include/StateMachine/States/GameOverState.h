#pragma once
#include "../IGameState.h"

class GameOverState : public IGameState
{
public:
	void onEnter(Context& context) override;
	void onExit(Context& context) override;
	StateId update(Context& context, float dt) override;
};
