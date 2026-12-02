#include "Audio/AudioFeedback.h"

void AudioFeedback::OnCollision(const SoundType& event)
{
	switch (event)
	{
	case SoundType::Box:
		//soundBank.Play();
		break;
	case SoundType::CageBroken:
		//soundBank.Play();
		break;
	default:
		break;
	}
}

void AudioFeedback::OnCageBroken()
{
	// ...
}

void AudioFeedback::OnGameOver(const Result& result)
{
	if (result) {
		result();
	}
}

void AudioFeedback::SoundBank::Play(KeyboardKey key)
{
	auto iteratorSound = sounds.find(key);

	if (iteratorSound != sounds.end()) {
		PlaySound(iteratorSound->second);
	}
}

void AudioFeedback::SoundBank::Unload()
{
	for (auto& [key, sound] : sounds) {
		UnloadSound(sound);
	}

	sounds.clear();
}
