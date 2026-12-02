#pragma once
#include "Audio/ICollisionListener.h"
#include <raylib.h>
#include <unordered_map>
#include <functional>

class AudioFeedback : public ICollisionListener
{
private:
	struct SoundBank {
		std::unordered_map<KeyboardKey, Sound> sounds = { };
		void Play(KeyboardKey key);
		void Unload();
	};
public:
	SoundBank soundBank;
	void OnCollision(const SoundType& event) override;
	void OnCageBroken();

	using Result = std::function<void()>&;
	void OnGameOver(const Result& result);
};