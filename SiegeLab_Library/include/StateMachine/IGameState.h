#pragma once
#include "Context.h"

enum class StateId
{
	None,
	Start,
	Playing,
	GameOver
};

enum class LifecyclePhase
{
	Enter,
	Exit
};

struct LifecycleEvent
{
	StateId state = StateId::None;
	LifecyclePhase phase = LifecyclePhase::Enter;

	bool operator==(const LifecycleEvent&) const = default;
};

class IGameState
{
public:
	virtual ~IGameState() = default;

	virtual void onEnter(Context& context) = 0;
	virtual void onExit(Context& context) = 0;

	virtual StateId update(Context& context, float dt) = 0;
};
