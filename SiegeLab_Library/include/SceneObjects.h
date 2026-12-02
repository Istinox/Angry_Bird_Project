#pragma once

#include <concepts>
#include <cstddef>
#include <utility>
#include <vector>

#include "GameEntity.h"
#include "ObjectPool.h"
#include "Physics/PhysicsRegistration.h"
#include "Physics/PhysicsWorld.h"

// Vérifie si la sous classe T est bien dérivé de GameEntity.
template<typename T>
concept GameEntityType = std::derived_from<T, GameEntity>;

template<std::size_t MaxEntities>
class SceneObjects
{
public:
	template<GameEntityType T, typename... Args>
		requires std::constructible_from<T, Args...> // Vérifie si la sous-classe T est constructible avec les arguments Args données.
	EntityId CreateEntity(Args&&... args) {
		return objectPool.template create<T>(std::forward<Args>(args)...); // "&&" = référence universelle.
	}

	GameEntity* Get(EntityId id);
	const GameEntity* Get(EntityId id) const;
	void FlushRemovals();
	void MarkForRemovals(EntityId id) { m_pendingRemovals.push_back(id); }

	PhysicsWorld GetPhysicWorld() { return m_physicWorld; }

private:
	ObjectPool<GameEntity, MaxEntities> m_objectPool;
	PhysicsWorld m_physicWorld;
	std::vector<EntityId> m_pendingRemovals;
};

template<std::size_t MaxEntities>
inline const GameEntity* SceneObjects<MaxEntities>::Get(EntityId id) const
{
	return m_objectPool.get(id);
}

template<std::size_t MaxEntities>
inline GameEntity* SceneObjects<MaxEntities>::Get(EntityId id)
{
	return m_objectPool.get(id);
}

template<std::size_t MaxEntities>
inline void SceneObjects<MaxEntities>::FlushRemovals()
{
	for (EntityId id : m_pendingRemovals) {
		m_objectPool.destroy(id);
	}

	m_pendingRemovals.clear();
}