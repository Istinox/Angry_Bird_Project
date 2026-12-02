#include "pch.h"
#include "framework.h"

#include "Game.h"
#include "ObjectPool.h"

#include "raylib.h"
#include "OrbitCamera.h"
#include "InputController.h"
#include "Launcher.h"
#include "TrajectoryPredictor.h"

#include <cstddef>
#include <vector>

constexpr float kAimRate = 30.0f;  
constexpr float kSpeedRate = 8.0f;  

void UpdateLauncher(Launcher& launcher_, InputController& input_, float dt_)
{
	InputController::InputLauncher selection;
	selection.selectTypeStandard = IsKeyPressed(KEY_ONE);
	selection.selectTypeHeavy = IsKeyPressed(KEY_TWO);
	launcher_.aim(selection);

	const float yaw = input_.ReadAxis(KEY_A, KEY_D) * kAimRate * dt_;
	const float pitch = input_.ReadAxis(KEY_G, KEY_T) * kAimRate * dt_;
	const float speed = input_.ReadAxis(KEY_Q, KEY_E) * kSpeedRate * dt_;
	launcher_.setAimParameters(launcher_.getAzimuth() + yaw,
		launcher_.getElevation() + pitch, launcher_.getSpeed() + speed);
}

void DrawPrediction(const TrajectoryResult& prediction_)
{
	for (std::size_t i = 1; i < prediction_.points.size(); ++i) {
		DrawLine3D(prediction_.points[i - 1], prediction_.points[i], SKYBLUE);
	}
	if (prediction_.hitKind != GhostHitKind::None) {
		DrawSphere(prediction_.contactPoint, 0.15f, YELLOW);
	}
}

const char* HitLabel(GhostHitKind kind_)
{
	if (kind_ == GhostHitKind::Ground) return "sol";
	if (kind_ == GhostHitKind::Obstacle) return "obstacle";
	return "aucun";
}

void Game::Run()
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(800, 600, "Orbit Camera");

	OrbitCamera camera({ 0.0f, 2.0f / 2.0f, 0.0f }, 10.f, 90.f);
	InputController cameraInput;
	camera.SetZoomSpeed(10.f);

	Launcher launcher({ -8.0f, 1.0f, 0.0f });
	launcher.setAimParameters(0.0f, 30.0f, 15.0f);
	const TrajectoryPredictor predictor;
	const std::vector<ObstacleSnapshot> obstacles = {
		ObstacleSnapshot{ { 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } }
	};

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		// update
		if (IsKeyPressed(KEY_R)) {
			camera.Reset();
		}

		camera.Update(cameraInput.Capture(), GetFrameTime());
		UpdateLauncher(launcher, cameraInput, GetFrameTime());

		const ShotSettings shot = launcher.shotSettings(
			launcher.getAzimuth(), 
			launcher.getElevation()
		);
		const TrajectoryResult prediction =
			predictor.predictUntilFirstContact(shot, obstacles);

		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode3D(camera.GetCamera());
		DrawCube({ 0.0f, 2.f / 2.0f, 0.0f }, 2.f, 2.f, 2.f, RED);
		DrawCubeWires({ 0.0f, 2.f / 2.0f, 0.0f }, 2.f, 2.f, 2.f, MAROON);
		DrawGrid(20, 1.0f);
		DrawSphere(shot.origin, 0.2f, GREEN);
		DrawPrediction(prediction);
		EndMode3D();

		DrawText("Flèches : orbite | Z/S : zoom | R : reset", 10, 10, 20, WHITE);
		DrawText("A/D : azimut | T/G : élévation | Q/E : vitesse | 1/2 : type", 10, 35, 20, WHITE);
		DrawText(TextFormat(
			"Azimut %.0f  Elevation %.0f  Vitesse %.1f  "
			"Contact : %s (pas %d)", 
			launcher.getAzimuth(),
			launcher.getElevation(), 
			launcher.getSpeed(),
			HitLabel(prediction.hitKind), prediction.hitStep),
			10, 60, 20, SKYBLUE);

		EndDrawing();
	}

	CloseWindow();
}
