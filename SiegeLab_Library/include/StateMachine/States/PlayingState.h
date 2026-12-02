#pragma once
#include "../IGameState.h"

class PlayingState : public IGameState
{
public:
	void onEnter(Context& context) override;
	void onExit(Context& context) override;
	StateId update(Context& context, float dt) override;

private:
	bool creditDestroyedCages(Context& context) const;
	bool tryFire(Context& context) const;
	StateId checkLoss(Context& context, float dt) const;
};
