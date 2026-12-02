#pragma once

class ICollisionListener
{
public:
	enum class SoundType { Box, CageBroken };
	SoundType soundType;

	virtual void OnCollision(const SoundType& event) = 0;
};

