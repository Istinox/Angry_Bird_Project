#pragma once
#include <vector>
#include "../EntityId.h"

enum class GameResult
{
	None,
	Win,
	Lose
};

struct GameCommands
{
	bool fire = false;
	bool start = false;
	bool restart = false;
};

struct Context
{
	int startingRounds = 3;
	int startingCages = 1;
	int cageScore = 100;
	float minimumRestTime = 1.0f;
	float settlingTimeout = 5.0f;

	int roundsRemaining = 0;
	int cagesRemaining = 0;
	int score = 0;
	int shotsFired = 0;
	bool shotRequested = false;
	bool rebuildRequested = false;
	GameResult result = GameResult::None;
	float restTime = 0.0f;
	float settlingTime = 0.0f;
	std::vector<EntityId> creditedCages;

	GameCommands commands;
	std::vector<EntityId> destroyedCages;

	bool projectileInFlight = false;
	bool worldQuiet = true;

	void resetForNewGame()
	{
		roundsRemaining = startingRounds;
		cagesRemaining = startingCages;
		score = 0;
		shotsFired = 0;
		shotRequested = false;
		result = GameResult::None;
		restTime = 0.0f;
		settlingTime = 0.0f;
		creditedCages.clear();
		destroyedCages.clear();
		commands = GameCommands{};
		projectileInFlight = false;
		worldQuiet = true;
	}
};
