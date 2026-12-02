#pragma once
#include <cstddef>
#include "EntityId.h"
#include "SceneObjects.h"
#include "StateMachine/Context.h"
#include "StateMachine/GameStateMachine.h"

constexpr std::size_t kMaxSceneEntities = 64;

using GameScene = SceneObjects<kMaxSceneEntities>;

class GameController
{
public:
	GameController();

	void processInput(const GameCommands& commands);
	void fixedTick(float dt);
	void restart();

	void notifyCageDestroyed(EntityId id);
	void observeWorld(bool projectileInFlight, bool worldQuiet);
	bool takeShotRequest();

	Context& context() { return m_context; }
	GameStateMachine& machine() { return m_machine; }
	GameScene& scene() { return m_scene; }

private:
	void rebuildWorld();

	Context m_context;
	GameScene m_scene;
	GameStateMachine m_machine;
};
