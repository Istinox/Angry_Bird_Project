#include "States/StartState.h"

void StartState::onEnter(Context& context)
{
	context.resetForNewGame();
	context.rebuildRequested = true;
}

void StartState::onExit(Context& context)
{
}

StateId StartState::update(Context& context, float dt)
{
	return context.commands.start ? StateId::Playing : StateId::None;
}
