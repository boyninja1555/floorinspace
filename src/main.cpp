#include <iostream>
#include <raylib.h>
#include "celestial-body.hpp"

int main()
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(1280, 720, "Floor in Space");

	CelestialBody sun(vec3_t{0.0, 0.0, 0.0}, 50.0, 500.0, 200.0);
	CelestialBody rockomon(vec3_t{0.0, 0.0, -300.0}, 5.0, 50.0, 9.81);
	rockomon.ApplyForce(vec3_t{100.0, 0.0, 0.0});

	while (!WindowShouldClose())
	{
		float delta = 0.1f;
		sun.Update(delta);
		rockomon.Update(delta);
		sun.Pull(delta, rockomon);
		rockomon.Pull(delta, sun);

		BeginDrawing();
			ClearBackground(BLACK);
		EndDrawing();
	}

	CloseWindow();
	return EXIT_SUCCESS;
}
