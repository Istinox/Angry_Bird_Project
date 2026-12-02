#pragma once
#include <vector>
#include "Context.h"
#include "IGameState.h"
#include "States/GameOverState.h"
#include "States/PlayingState.h"
#include "States/StartState.h"

class GameStateMachine
{
public:
	explicit GameStateMachine(Context& context);

	void start();
	void transition(StateId next);
	void update(float dt);

	StateId currentState() const { return m_current; }
	const std::vector<LifecycleEvent>& lifecycleLog() const { return m_log; }
	void clearLifecycleLog() { m_log.clear(); }

private:
	IGameState& stateFor(StateId id);
	void changeState(StateId next);

	Context& m_context;
	StartState m_start;
	PlayingState m_playing;
	GameOverState m_gameOver;
	StateId m_current = StateId::None;
	StateId m_queued = StateId::None;
	bool m_transitioning = false;
	std::vector<LifecycleEvent> m_log;
};
