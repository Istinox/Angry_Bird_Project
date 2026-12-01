#include "States/PlayingState.h"

#include <algorithm>

namespace
{
	constexpr float kTimeEpsilon = 1e-4f;

	bool IsSameId(const EntityId& a, const EntityId& b)
	{
		return a.slot == b.slot && a.generation == b.generation;
	}
}

void PlayingState::onEnter(Context& context)
{
	context.restTime = 0.0f;
	context.settlingTime = 0.0f;
}

void PlayingState::onExit(Context& context)
{
}

StateId PlayingState::update(Context& context, float dt)
{
	if (context.commands.restart)
		return StateId::Start;

	if (creditDestroyedCages(context))
	{
		context.result = GameResult::Win;
		return StateId::GameOver;
	}

	if (context.commands.fire && tryFire(context))
		return StateId::None;

	return checkLoss(context, dt);
}

bool PlayingState::creditDestroyedCages(Context& context) const
{
	bool credited = false;
	for (const EntityId& id : context.destroyedCages)
	{
		const bool known = std::any_of(context.creditedCages.begin(), context.creditedCages.end(),
			[&id](const EntityId& other) { return IsSameId(id, other); });
		if (known || context.cagesRemaining <= 0)
			continue;

		context.creditedCages.push_back(id);
		--context.cagesRemaining;
		context.score += context.cageScore;
		credited = true;
	}
	context.destroyedCages.clear();
	return credited && context.cagesRemaining == 0;
}

bool PlayingState::tryFire(Context& context) const
{
	if (context.roundsRemaining <= 0)
		return false;

	--context.roundsRemaining;
	++context.shotsFired;
	context.shotRequested = true;
	context.restTime = 0.0f;
	context.settlingTime = 0.0f;
	return true;
}

StateId PlayingState::checkLoss(Context& context, float dt) const
{
	if (context.roundsRemaining > 0 || context.projectileInFlight)
	{
		context.restTime = 0.0f;
		context.settlingTime = 0.0f;
		return StateId::None;
	}

	context.settlingTime += dt;
	context.restTime = context.worldQuiet ? context.restTime + dt : 0.0f;

	const bool settled = context.restTime + kTimeEpsilon >= context.minimumRestTime;
	const bool timedOut = context.settlingTime + kTimeEpsilon >= context.settlingTimeout;
	if (!settled && !timedOut)
		return StateId::None;

	context.result = GameResult::Lose;
	return StateId::GameOver;
}
