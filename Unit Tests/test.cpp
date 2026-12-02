#include "pch.h"

#include <gtest/gtest.h>

#include <include/ObjectPool.h>
#include <include/SceneObjects.h>

#include <include/Launcher.h>
#include <include/ShotSettings.h>
#include <include/InputController.h>

#include <raymath.h> // Ne pas déplacer, ça crée des conflits de vector3.

#include <include/CameraManager.h>
#include <include/ICameraController.h>
#include <include/OrbitCamera.h>

// P01 - P05
TEST(Pool, CapacityLimit)
{
	ObjectPool<int, 3> pool;
	const EntityId a = pool.create(10);
	const EntityId b = pool.create(20);
	const EntityId c = pool.create(30);

	const EntityId overflow = pool.create(40);
	EXPECT_FALSE(pool.isValid(overflow));
	EXPECT_EQ(pool.get(overflow), nullptr);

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
	const EntityId a = pool.create(7);
	pool.destroy(a);
	const EntityId b = pool.create(42);

	EXPECT_EQ(a.slot, 0);
	EXPECT_EQ(b.slot, 0);
	EXPECT_NE(b.generation, a.generation); // donc l'ID de B differe de celui de A
}

TEST(Pool, StaleHandleRejected)
{
	ObjectPool<int, 1> pool;
	const EntityId a = pool.create(7);
	pool.destroy(a);
	const EntityId b = pool.create(42);

	EXPECT_EQ(pool.get(a), nullptr);
	ASSERT_NE(pool.get(b), nullptr);
	EXPECT_EQ(*pool.get(b), 42);
}

TEST(Pool, LiveAddressStable)
{
	ObjectPool<int, 3> pool;
	const EntityId a = pool.create(10);
	const int* p = pool.get(a);
	ASSERT_NE(p, nullptr);

	pool.create(20);
	pool.create(30);

	EXPECT_EQ(pool.get(a), p);
	EXPECT_EQ(*pool.get(a), 10);
}

TEST(Pool, ClearInvalidatesHandles)
{
	ObjectPool<int, 2> pool;
	const EntityId a = pool.create(10);
	const EntityId b = pool.create(20);

	pool.clear();

	EXPECT_FALSE(pool.isValid(a));
	EXPECT_FALSE(pool.isValid(b));
	EXPECT_EQ(pool.getSize(), 0u);

	const EntityId c = pool.create(30);
	const EntityId d = pool.create(40);
	ASSERT_NE(pool.get(c), nullptr);
	ASSERT_NE(pool.get(d), nullptr);
	EXPECT_EQ(*pool.get(c), 30);
	EXPECT_EQ(*pool.get(d), 40);

	// Les anciens ID restent invalides meme apres reutilisation des slots
	EXPECT_FALSE(pool.isValid(a));
	EXPECT_FALSE(pool.isValid(b));
}

// #######################################

TEST(launcher, ZeroAzimuthHasNoZComponent)
{
	Launcher launcher;
	InputController input;
	ShotSettings shotSettings = launcher.shotSettings(0, 30);
	launcher.aim(input.inputLauncher);

	EXPECT_NEAR(shotSettings.direction.x, 0.8660, 1e-4); // à 0.025 près c'est correct...
	EXPECT_EQ(shotSettings.direction.y, 0.5000);
	EXPECT_NEAR(shotSettings.direction.z, 0.0000, 1e-4);
}

TEST(launcher, DirectionIsNormalized)
{
	// CASE 1
	Launcher launcher_C1;
	InputController input_C1;
	ShotSettings shotSettings_C1 = launcher_C1.shotSettings(30, 30);

	launcher_C1.aim(input_C1.inputLauncher);
	float length_C1 = Vector3Length(shotSettings_C1.direction);

	// CASE 2
	Launcher launcher_C2;
	InputController input_C2;
	ShotSettings shotSettings_C2 = launcher_C2.shotSettings(-30, 45);
	launcher_C2.aim(input_C2.inputLauncher);
	float length_C2 = Vector3Length(shotSettings_C2.direction);

	// EXPECT_NEAR car les tests s'invalident à cause des virgules qui suivent, au millième près.
	EXPECT_EQ(shotSettings_C1.direction.x, 0.7500);
	EXPECT_EQ(shotSettings_C1.direction.y, 0.5000);
	EXPECT_NEAR(shotSettings_C1.direction.z, 0.4330, 1e-4);

	EXPECT_NEAR(shotSettings_C2.direction.x, 0.6124, 1e-4);
	EXPECT_NEAR(shotSettings_C2.direction.y, 0.7071, 1e-4);
	EXPECT_NEAR(shotSettings_C2.direction.z, -0.3536, 1e-4);
}

TEST(launcher, ParametersAreClamped)
{
	Launcher launcher;
	launcher.setAimParameters(45, -10, 30);
	float azimuth = launcher.getAzimuth();
	float elevation = launcher.getElevation();
	float speed = launcher.getSpeed();

	EXPECT_EQ(azimuth, 30);
	EXPECT_EQ(elevation, 5);
	EXPECT_EQ(speed, 22);
}

TEST(launcher, AimIsIndependentFromCamera)
{
	OrbitCamera orbit({ 2.0f, 1.0f, 0.0f }, 10.0f, 90.0f);
	Launcher launcher;
	InputController input;
	ShotSettings shotSettings = launcher.shotSettings(20.f, 30.f);
	orbit.SetYawPitch(0, 0);
	launcher.aim(input.inputLauncher);

	EXPECT_NEAR(shotSettings.direction.x, 0.8138f, 1e-4);
	EXPECT_NEAR(shotSettings.direction.y, 0.5000f, 1e-4);
	EXPECT_NEAR(shotSettings.direction.z, 0.2962f, 1e-4);

	orbit.SetYaw(120);
	launcher.aim(input.inputLauncher);

	EXPECT_NEAR(shotSettings.direction.x, 0.8138f, 1e-4);
	EXPECT_NEAR(shotSettings.direction.y, 0.5000f, 1e-4);
	EXPECT_NEAR(shotSettings.direction.z, 0.2962f, 1e-4);
}

TEST(launcher, SelectsConcreteProjectileKind)
{
	Launcher launcher;
}

// #######################################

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