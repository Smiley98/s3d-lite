#include <raylib.h>
#include <rlgl.h>

// TODO - 1) Change buildscript to remove raymath and unnecessary files such as rcamera and rgestures from project
// TODO - 2) Setup unity build?
// TODO - 3) Stop tracking Visual Studio projects & solution
// Note: rlgl requires FSQ shader so better to stick to textures module
// Realistically, get s3d working in raylib, then worry about builscript stuff

int main()
{
	InitWindow(800, 800, "Game");
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);
		DrawCircleV(GetMousePosition(), 20.0f, RED);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}
