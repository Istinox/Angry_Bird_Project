#include "StateMachine/GameStateMachine.h"

GameStateMachine::GameStateMachine(Context& context)
	: m_context(context)
{
}

void GameStateMachine::start()
{
	if (m_current == StateId::None)
		transition(StateId::Start);
}

void GameStateMachine::transition(StateId next)
{
	if (next == StateId::None || next == m_current)
		return;

	if (m_transitioning)
	{
		m_queued = next;
		return;
	}

	m_transitioning = true;
	while (next != StateId::None)
	{
		if (next != m_current)
			changeState(next);
		next = m_queued;
		m_queued = StateId::None;
	}
	m_transitioning = false;
}

void GameStateMachine::update(float dt)
{
	if (m_current == StateId::None)
		return;

	const StateId next = stateFor(m_current).update(m_context, dt);
	m_context.commands = GameCommands{};
	transition(next);
}

void GameStateMachine::changeState(StateId next)
{
	if (m_current != StateId::None)
	{
		m_log.push_back({ m_current, LifecyclePhase::Exit });
		stateFor(m_current).onExit(m_context);
	}

	m_current = next;
	m_log.push_back({ m_current, LifecyclePhase::Enter });
	stateFor(m_current).onEnter(m_context);
}

IGameState& GameStateMachine::stateFor(StateId id)
{
	switch (id)
	{
	case StateId::Playing:
		return m_playing;
	case StateId::GameOver:
		return m_gameOver;
	default:
		return m_start;
	}
}
