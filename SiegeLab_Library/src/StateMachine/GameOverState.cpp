#include "States/GameOverState.h"

void GameOverState::onEnter(Context& context)
{
	context.destroyedCages.clear();
}

void GameOverState::onExit(Context& context)
{
}

StateId GameOverState::update(Context& context, float dt)
{
	context.destroyedCages.clear();
	return context.commands.restart ? StateId::Start : StateId::None;
}
