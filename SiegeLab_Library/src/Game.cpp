#include "pch.h"
#include "framework.h"

#include "Game.h"
#include "ObjectPool.h"

#include "raylib.h"
#include "OrbitCamera.h"
#include "InputController.h"


void Game::Run()
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(800, 600, "Orbit Camera");

	OrbitCamera camera({ 0.0f, 2.0f / 2.0f, 0.0f }, 10.f, 90.f);
	InputController cameraInput;
	camera.SetZoomSpeed(10.f);

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		// update
		if (IsKeyPressed(KEY_R)) {
			camera.Reset();
		}

		camera.Update(cameraInput.capture(), GetFrameTime());

		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode3D(camera.GetCamera());
		DrawCube({ 0.0f, 2.f / 2.0f, 0.0f }, 2.f, 2.f, 2.f, RED);
		DrawCubeWires({ 0.0f, 2.f / 2.0f, 0.0f }, 2.f, 2.f, 2.f, MAROON);
		DrawGrid(20, 1.0f);
		EndMode3D();

		DrawText("Flèches : orbite | Z/S : zoom | R : reset", 10, 10, 20, WHITE);

		EndDrawing();
	}

	CloseWindow();
}
