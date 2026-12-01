#include "GameController.h"

GameController::GameController()
	: m_machine(m_context)
{
	m_machine.start();
	rebuildWorld();
}

void GameController::processInput(const GameCommands& commands)
{
	m_context.commands.fire = m_context.commands.fire || commands.fire;
	m_context.commands.start = m_context.commands.start || commands.start;
	m_context.commands.restart = m_context.commands.restart || commands.restart;
}

void GameController::fixedTick(float dt)
{
	m_machine.update(dt);
	m_scene.flushRemovals();
	if (m_context.rebuildRequested) {
		rebuildWorld();
	}
}

void GameController::restart()
{
	m_machine.transition(StateId::Start);
	m_context.resetForNewGame();
	rebuildWorld();
}

void GameController::notifyCageDestroyed(EntityId id)
{
	m_context.destroyedCages.push_back(id);
}

void GameController::observeWorld(bool projectileInFlight, bool worldQuiet)
{
	m_context.projectileInFlight = projectileInFlight;
	m_context.worldQuiet = worldQuiet;
}

bool GameController::takeShotRequest()
{
	const bool requested = m_context.shotRequested;
	m_context.shotRequested = false;
	return requested;
}

void GameController::rebuildWorld()
{
	m_scene.clear();
	m_context.rebuildRequested = false;
}
