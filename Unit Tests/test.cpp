#include "pch.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <cmath>

#include <include/ObjectPool.h>
#include <include/SceneObjects.h>

#include <include/CameraManager.h>
#include <include/ICameraController.h>
#include <include/OrbitCamera.h>

// P01 - P05
TEST(Pool, CapacityLimit)
{
	ObjectPool<int, 3> pool;
	const EntityId a = pool.create(std::make_unique<int>(10));
	const EntityId b = pool.create(std::make_unique<int>(20));
	const EntityId c = pool.create(std::make_unique<int>(30));

	EXPECT_THROW(pool.create(std::make_unique<int>(40)), std::out_of_range);

	ASSERT_TRUE(pool.isValid(a));
	ASSERT_TRUE(pool.isValid(b));
	ASSERT_TRUE(pool.isValid(c));
	EXPECT_EQ(*pool.get(a), 10);
	EXPECT_EQ(*pool.get(b), 20);
	EXPECT_EQ(*pool.get(c), 30);
	EXPECT_EQ(pool.getSize(), 3u);
}

TEST(Pool, RecycledSlotChangesGeneration)
{
	ObjectPool<int, 1> pool;
	const EntityId a = pool.create(std::make_unique<int>(7));
	pool.destroy(a);
	const EntityId b = pool.create(std::make_unique<int>(42));

	EXPECT_EQ(a.slot, 0);
	EXPECT_EQ(b.slot, 0);
	EXPECT_NE(b.generation, a.generation); // donc l'ID de B differe de celui de A
}

TEST(Pool, StaleHandleRejected)
{
	ObjectPool<int, 1> pool;
	const EntityId a = pool.create(std::make_unique<int>(7));
	pool.destroy(a);
	const EntityId b = pool.create(std::make_unique<int>(42));

	EXPECT_EQ(pool.get(a), nullptr);
	ASSERT_NE(pool.get(b), nullptr);
	EXPECT_EQ(*pool.get(b), 42);
}

TEST(Pool, LiveAddressStable)
{
	ObjectPool<int, 3> pool;
	const EntityId a = pool.create(std::make_unique<int>(10));
	const int* p = pool.get(a);
	ASSERT_NE(p, nullptr);

	pool.create(std::make_unique<int>(20));
	pool.create(std::make_unique<int>(30));

	EXPECT_EQ(pool.get(a), p);
	EXPECT_EQ(*pool.get(a), 10);
}

TEST(Pool, ClearInvalidatesHandles)
{
	ObjectPool<int, 2> pool;
	const EntityId a = pool.create(std::make_unique<int>(10));
	const EntityId b = pool.create(std::make_unique<int>(20));

	pool.clear();

	EXPECT_FALSE(pool.isValid(a));
	EXPECT_FALSE(pool.isValid(b));
	EXPECT_EQ(pool.getSize(), 0);

	const EntityId c = pool.create(std::make_unique<int>(30));
	ASSERT_NE(pool.get(c), nullptr);
	EXPECT_EQ(*pool.get(c), 30);

	// Les anciens ID restent invalides meme apres reutilisation d'un slot
	EXPECT_FALSE(pool.isValid(a));
	EXPECT_FALSE(pool.isValid(b));
}

// GO01 (Presque fait), GO05, GO06 (Pas fait)

TEST(SceneObjects, EntitiesFactoryCreatesDerivedTypes)
{
	class StandardProjectile : public GameEntity {};
	class HeavyProjectile : public GameEntity {};

	SceneObjects<4> scene;
	const EntityId a = scene.createEntity<StandardProjectile>();
	const EntityId b = scene.createEntity<HeavyProjectile>();

	GameEntity* first = scene.get(a);
	GameEntity* second = scene.get(b);

	ASSERT_NE(first, nullptr);
	ASSERT_NE(second, nullptr);
}

// C01 - C05; CAM06 


float Distance(Vector3 a, Vector3 b) {
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	const float dz = a.z - b.z;
	return std::sqrt(dx * dx + dy * dy + dz * dz);
}

void ExpectVector(Vector3 actual, float x, float y, float z, float tolerence) {
	EXPECT_NEAR(actual.x, x, tolerence);
	EXPECT_NEAR(actual.y, y, tolerence);
	EXPECT_NEAR(actual.z, z, tolerence);
}

TEST(Camera, TargetAndRadiusRemainStable)
{
	constexpr float PositionTolerance = 1e-3f;

	OrbitCamera orbit({ 2.0f, 1.0f, 0.0f }, 10.0f, 90.0f);
	const Vector3 target = { 2.0f, 1.0f, 0.0f };

	orbit.SetYawPitch(0.0f, 20.0f);
	ExpectVector(orbit.GetPosition(), 2.0f, 4.4202f, 9.3969f, PositionTolerance);
	EXPECT_NEAR(Distance(orbit.GetPosition(), target), 10.0f, PositionTolerance);

	orbit.SetYawPitch(90.0f, 30.0f);
	ExpectVector(orbit.GetPosition(), 10.6603f, 6.0f, 0.0f, PositionTolerance);
	ExpectVector(orbit.GetCamera().target, 2.0f, 1.0f, 0.0f, PositionTolerance);
	EXPECT_NEAR(Distance(orbit.GetPosition(), target), 10.0f, PositionTolerance);
}
