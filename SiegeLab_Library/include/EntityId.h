#pragma once
class EntityId
{
public:
	bool operator==(const EntityId&) const = default;

	int slot = -1; // Case actuel.
	int generation = 0;
};

