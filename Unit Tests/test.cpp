#include "pch.h"

#include <gtest/gtest.h>

#include <include/ObjectPool.h>
#include <include/SceneObjects.h>

#include <include/Launcher.h>
#include <include/ShotSettings.h>
#include <include/InputController.h>

#include <raymath.h> // Ne pas déplacer, ça crée des conflits de vector3.

#include <include/GameController.h>
#include <include/CameraManager.h>
#include <include/ICameraController.h>
#include <include/OrbitCamera.h>
#include <include/FreeCamera.h>
#include <include/TrajectoryPredictor.h>

#include <vector>
#include <cyclone/body.h>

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

constexpr float kStep = 1.0f / 60.0f;
const EntityId kCageId = { 0, 1 };

void Tick(GameController& game, GameCommands commands = {}, float dt = kStep) {
	game.processInput(commands);
	game.fixedTick(dt);
}

void TickMany(GameController& game, int frames) {
	for (int i = 0; i < frames; ++i) {
		Tick(game);
	}
}

void StartPlaying(GameController& game) {
	Tick(game, { .start = true });
}

void WinGame(GameController& game) {
	game.notifyCageDestroyed(kCageId);
	Tick(game);
}

void FireAllRounds(GameController& game) {
	while (game.context().roundsRemaining > 0) {
		Tick(game, { .fire = true });
	}
}

StateId CurrentState(GameController& game) {
	return game.machine().currentState();
}

ShotSettings MakeShot(Vector3 origin, Vector3 velocity) {
	const float speed = Vector3Length(velocity);
	ShotSettings shot;
	shot.origin = origin;
	shot.speed = speed;
	shot.direction = Vector3Scale(velocity, 1.0f / speed);
	return shot;
}

// C01 - C05; CAM06 

constexpr float kPositionTolerance = 1e-3f;
constexpr float kDirectionTolerance = 1e-4f;
constexpr float kAngleTolerance = 1e-3f;

TEST(launcher, SelectsConcreteProjectileKind)
{
	Launcher launcher;
}

OrbitCamera MakeFlatOrbit(float speed)
{
	OrbitCamera orbit({ 0.0f, 0.0f, 0.0f }, 10.0f, speed);

	orbit.SetPitchLimits(-80.0f, 80.0f);
	orbit.SetYawPitch(0.0f, 0.0f);

	return orbit;
}

void HoldYaw(OrbitCamera& orbit, int frames, float dt) {
	InputSnapshot input;

	input.orbitYawAxis = 1.0f;
	for (int i = 0; i < frames; ++i) {
		orbit.Update(input, dt);
	}
}

Vector3 LaunchDirection(float azimuth, float elevation) {
	const float a = azimuth * DEG2RAD;
	const float e = elevation * DEG2RAD;

	return { std::cos(e) * std::cos(a), std::sin(e), std::cos(e) * std::sin(a) };
}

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
	EXPECT_EQ(pool.getSize(), 0);

	const EntityId c = pool.create(30);
	ASSERT_NE(pool.get(c), nullptr);
	EXPECT_EQ(*pool.get(c), 30);

	// Les anciens ID restent invalides meme apres reutilisation d'un slot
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
	ExpectVector(shotSettings_C1.direction, 0.7500f, 0.5000f, 0.4330f, 1e-4f);
	ExpectVector(shotSettings_C2.direction, 0.6124f, 0.7071f, -0.3536f, 1e-4f);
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

	ExpectVector(shotSettings.direction, 0.8138f, 0.5000f, 0.2962f, 1e-4f);

	orbit.SetYaw(120);
	launcher.aim(input.inputLauncher);

	ExpectVector(shotSettings.direction, 0.8138f, 0.5000f, 0.2962f, 1e-4f);
}

TEST(Camera, TargetAndRadiusRemainStable) {
	OrbitCamera orbit({ 2.0f, 1.0f, 0.0f }, 10.0f, 90.0f);
	const Vector3 target = { 2.0f, 1.0f, 0.0f };

	orbit.SetYawPitch(0.0f, 20.0f);
	ExpectVector(orbit.GetPosition(), 2.0f, 4.4202f, 9.3969f, kPositionTolerance);
	EXPECT_NEAR(Distance(orbit.GetPosition(), target), 10.0f, kPositionTolerance);

	orbit.SetYawPitch(90.0f, 30.0f);
	ExpectVector(orbit.GetPosition(), 10.6603f, 6.0f, 0.0f, kPositionTolerance);
	ExpectVector(orbit.GetCamera().target, 2.0f, 1.0f, 0.0f, kPositionTolerance);
	EXPECT_NEAR(Distance(orbit.GetPosition(), target), 10.0f, kPositionTolerance);
}

TEST(Camera, PitchAndZoomAreClamped) {
	OrbitCamera orbit({ 0.0f, 0.0f, 0.0f }, 10.0f, 90.0f);

	orbit.SetPitchLimits(10.0f, 80.0f);
	orbit.SetDistanceLimits(4.0f, 25.0f);
	orbit.SetYawPitch(0.0f, -30.0f);
	orbit.SetDistance(2.0f);
	
	EXPECT_NEAR(orbit.GetPitch(), 10.0f, kAngleTolerance);
	
	EXPECT_NEAR(orbit.GetDistance(), 4.0f, kPositionTolerance);
	
	orbit.SetYawPitch(0.0f, 100.0f);
	orbit.SetDistance(40.0f);
	
	EXPECT_NEAR(orbit.GetPitch(), 80.0f, kAngleTolerance);
	EXPECT_NEAR(orbit.GetDistance(), 25.0f, kPositionTolerance);
}

TEST(Camera, FullTurnReturnsToSamePose) {
	OrbitCamera orbit({ 0.0f, 0.0f, 0.0f }, 10.0f, 90.0f);

	orbit.SetYawPitch(30.0f, 20.0f);
	const Vector3 before = orbit.GetPosition();
	ExpectVector(before, 4.6985f, 3.4202f, 8.1380f, kPositionTolerance);

	orbit.SetYawPitch(390.0f, 20.0f);
	const Vector3 after = orbit.GetPosition();
	ExpectVector(after, 4.6985f, 3.4202f, 8.1380f, kPositionTolerance);

	EXPECT_LT(Distance(before, after), 1e-4f);
}

TEST(Camera, RotationSpeedUsesDeltaTime) {
	OrbitCamera single = MakeFlatOrbit(90.0f);
	OrbitCamera split = MakeFlatOrbit(90.0f);

	HoldYaw(single, 1, 0.5f);
	HoldYaw(split, 2, 0.25f);

	EXPECT_NEAR(single.GetYaw(), 45.0f, kAngleTolerance);
	EXPECT_NEAR(split.GetYaw(), 45.0f, kAngleTolerance);

	ExpectVector(single.GetPosition(), 7.0711f, 0.0f, 7.0711f, kPositionTolerance);
	ExpectVector(split.GetPosition(), 7.0711f, 0.0f, 7.0711f, kPositionTolerance);
	
	EXPECT_LT(Distance(single.GetPosition(), split.GetPosition()), kPositionTolerance);
}

TEST(Camera, KeyboardIsFrameRateIndependent) {
	OrbitCamera at60 = MakeFlatOrbit(30.0f);
	OrbitCamera at30 = MakeFlatOrbit(30.0f);
	
	HoldYaw(at60, 60, 1.0f / 60.0f);
	HoldYaw(at30, 30, 1.0f / 30.0f);
	
	EXPECT_NEAR(at60.GetYaw(), 30.0f, kAngleTolerance);
	EXPECT_NEAR(at30.GetYaw(), 30.0f, kAngleTolerance);
	
	ExpectVector(at60.GetPosition(), 5.0f, 0.0f, 8.6603f, kPositionTolerance);
	ExpectVector(at30.GetPosition(), 5.0f, 0.0f, 8.6603f, kPositionTolerance);
	ExpectVector(at60.GetTarget(), 0.0f, 0.0f, 0.0f, kPositionTolerance);
	
	EXPECT_NEAR(at60.GetPitch(), 0.0f, kAngleTolerance);
	EXPECT_NEAR(at30.GetPitch(), 0.0f, kAngleTolerance);
}

TEST(Camera, ManagerCanReplaceController) {
	OrbitCamera orbit({ 0.0f, 0.0f, 0.0f }, 10.0f, 90.0f);
	FreeCamera freeCamera({ 5.0f, 2.0f, 5.0f }, 5.0f, 90.0f);
	CameraManager manager;
	
	manager.SetActive(&orbit);
	ExpectVector(manager.GetCamera().position, orbit.GetPosition().x, orbit.GetPosition().y, orbit.GetPosition().z, kPositionTolerance);
	
	manager.SetActive(&freeCamera);
	ExpectVector(manager.GetCamera().position, 5.0f, 2.0f, 5.0f, kPositionTolerance);
	ExpectVector(LaunchDirection(20.0f, 30.0f), 0.8138f, 0.5000f, 0.2962f, kDirectionTolerance);
}

// GS01 - GS09

TEST(GameState, StartToPlaying) {
	GameController game;

	Tick(game, { .fire = true });
	EXPECT_EQ(CurrentState(game), StateId::Start);
	EXPECT_EQ(game.context().shotsFired, 0);

	Tick(game, { .start = true });
	EXPECT_EQ(CurrentState(game), StateId::Playing);
	EXPECT_EQ(game.context().roundsRemaining, 3);
	EXPECT_EQ(game.context().cagesRemaining, 1);
}

TEST(GameState, WinShowsGameOver) {
	GameController game;
	StartPlaying(game);

	WinGame(game);
	EXPECT_EQ(CurrentState(game), StateId::GameOver);
	EXPECT_EQ(game.context().result, GameResult::Win);
	EXPECT_EQ(game.context().cagesRemaining, 0);
	EXPECT_EQ(game.context().score, game.context().cageScore);

	WinGame(game);
	EXPECT_EQ(CurrentState(game), StateId::GameOver);
	EXPECT_EQ(game.context().score, game.context().cageScore);
}

TEST(GameState, LoseWaitsForSettling) {
	GameController game;
	StartPlaying(game);
	FireAllRounds(game);
	ASSERT_EQ(game.context().roundsRemaining, 0);

	game.observeWorld(true, false);
	TickMany(game, 120);
	EXPECT_EQ(CurrentState(game), StateId::Playing);

	game.observeWorld(false, true); 
	TickMany(game, 59);
	EXPECT_EQ(CurrentState(game), StateId::Playing);

	TickMany(game, 31); 
	EXPECT_EQ(CurrentState(game), StateId::GameOver);
	EXPECT_EQ(game.context().result, GameResult::Lose);
}

TEST(GameState, RestartResetsEverything) {
	GameController game;
	StartPlaying(game);
	const EntityId a = game.scene().createEntity<GameEntity>();
	const EntityId b = game.scene().createEntity<GameEntity>();
	WinGame(game);
	ASSERT_EQ(CurrentState(game), StateId::GameOver);
	ASSERT_EQ(game.context().score, game.context().cageScore);

	Tick(game, { .restart = true });
	EXPECT_EQ(CurrentState(game), StateId::Start);
	EXPECT_EQ(game.context().score, 0);
	EXPECT_EQ(game.context().roundsRemaining, 3);
	EXPECT_EQ(game.context().cagesRemaining, 1);
	EXPECT_EQ(game.scene().get(a), nullptr);
	EXPECT_EQ(game.scene().get(b), nullptr);

	Tick(game, { .start = true });
	EXPECT_EQ(CurrentState(game), StateId::Playing);
}

TEST(GameState, PlayingOnlyAcceptsFire) {
	GameController game;

	Tick(game, { .fire = true });
	EXPECT_EQ(game.context().shotsFired, 0);

	StartPlaying(game);
	Tick(game, { .fire = true });
	Tick(game);
	Tick(game);
	EXPECT_EQ(game.context().shotsFired, 1);
	EXPECT_EQ(game.context().roundsRemaining, 2);

	WinGame(game);
	ASSERT_EQ(CurrentState(game), StateId::GameOver);
	Tick(game, { .fire = true });
	EXPECT_EQ(game.context().shotsFired, 1);
	EXPECT_EQ(game.context().roundsRemaining, 2);
}

TEST(GameState, EnterExitCalledExactlyOnceInOrder) {
	GameController game;
	StartPlaying(game);
	WinGame(game);
	Tick(game, { .restart = true });

	const std::vector<LifecycleEvent> expected = {
		{ StateId::Start, LifecyclePhase::Enter },
		{ StateId::Start, LifecyclePhase::Exit },
		{ StateId::Playing, LifecyclePhase::Enter },
		{ StateId::Playing, LifecyclePhase::Exit },
		{ StateId::GameOver, LifecyclePhase::Enter },
		{ StateId::GameOver, LifecyclePhase::Exit },
		{ StateId::Start, LifecyclePhase::Enter },
	};
	EXPECT_TRUE(game.machine().lifecycleLog() == expected);
}

TEST(GameState, NoOpTransitionHasNoLifecycleCallbacks) {
	GameController game;
	StartPlaying(game);
	game.machine().clearLifecycleLog();

	for (int i = 0; i < 3; ++i)
		game.machine().transition(StateId::Playing);
	TickMany(game, 120);

	EXPECT_TRUE(game.machine().lifecycleLog().empty());
	EXPECT_EQ(CurrentState(game), StateId::Playing);
}

TEST(GameState, SettlingTimeoutPreventsSoftlock) {
	GameController game;
	StartPlaying(game);
	FireAllRounds(game);
	game.observeWorld(false, false);
	game.machine().clearLifecycleLog();

	TickMany(game, 300);

	EXPECT_EQ(CurrentState(game), StateId::GameOver);
	EXPECT_EQ(game.context().result, GameResult::Lose);
	const LifecycleEvent entered = { StateId::GameOver, LifecyclePhase::Enter };
	const auto& log = game.machine().lifecycleLog();
	EXPECT_EQ(std::count(log.begin(), log.end(), entered), 1);
	EXPECT_EQ(log.size(), 2u);
}

TEST(Trajectory, StartsAtLauncher) {
	TrajectoryPredictor predictor;
	GhostProfile profile;
	profile.radius = 0.20f;

	const TrajectoryResult result = predictor.predictUntilFirstContact(
		MakeShot({ -8.0f, 1.0f, 0.0f }, { 10.0f, 5.0f, 0.0f }), profile, {});

	ASSERT_FALSE(result.points.empty());
	ExpectVector(result.points.front(), -8.0f, 1.0f, 0.0f, 1e-4f);
}

TEST(Trajectory, StopsAtFirstGroundContact) {
	TrajectoryPredictor predictor(kStep, 120);
	GhostProfile profile;
	profile.radius = 0.50f;
	profile.gravity = { 0.0f, 0.0f, 0.0f };

	const TrajectoryResult result = predictor.predictUntilFirstContact(
		MakeShot({ 0.0f, 1.51f, 0.0f }, { 0.0f, -1.0f, 0.0f }), profile, {});

	EXPECT_EQ(result.hitKind, GhostHitKind::Ground);
	EXPECT_EQ(result.hitStep, 61);
	EXPECT_EQ(result.points.size(), 62u);
	EXPECT_NEAR(result.points.back().y, 0.4933f, 0.005f);
	EXPECT_NEAR(result.contactPoint.y, 0.0f, 0.01f);
}

TEST(Trajectory, DoesNotModifyPhysicsState) {
	cyclone::RigidBody witness;
	witness.setPosition(-8.0, 1.0, 0.0);
	witness.setVelocity(12.0, 5.0, 0.0);

	TrajectoryPredictor predictor(kStep, 20);
	const TrajectoryResult result = predictor.predictUntilFirstContact(
		MakeShot({ -8.0f, 1.0f, 0.0f }, { 12.0f, 5.0f, 0.0f }));

	EXPECT_EQ(result.points.size(), 21u);
	EXPECT_EQ(result.hitKind, GhostHitKind::None);
	EXPECT_NEAR(witness.getPosition().x, -8.0, 1e-4);
	EXPECT_NEAR(witness.getPosition().y, 1.0, 1e-4);
	EXPECT_NEAR(witness.getPosition().z, 0.0, 1e-4);
	EXPECT_NEAR(witness.getVelocity().x, 12.0, 1e-4);
	EXPECT_NEAR(witness.getVelocity().y, 5.0, 1e-4);
	EXPECT_NEAR(witness.getVelocity().z, 0.0, 1e-4);
}

TEST(Trajectory, StopsAtNearestObstacle) {
	TrajectoryPredictor predictor;
	GhostProfile profile;
	profile.radius = 0.20f;
	profile.gravity = { 0.0f, 0.0f, 0.0f };

	ObstacleSnapshot box;
	box.center = { 0.0f, 1.0f, 0.0f };
	box.halfSize = { 0.25f, 0.25f, 0.25f };
	const std::vector<ObstacleSnapshot> obstacles{ box };

	const TrajectoryResult result = predictor.predictUntilFirstContact(
		MakeShot({ -2.03f, 1.0f, 0.0f }, { 3.0f, 0.0f, 0.0f }), profile,
		obstacles);

	EXPECT_EQ(result.hitKind, GhostHitKind::Obstacle);
	EXPECT_EQ(result.hitObstacleIndex, 0);
	EXPECT_EQ(result.hitStep, 32);
	EXPECT_LE(result.points.size(), 33u);
	EXPECT_NEAR(result.points.back().x, -0.43f, 0.005f);
}
