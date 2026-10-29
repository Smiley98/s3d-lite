#include <raylib.h>
#include <rlgl.h>
#include <cassert>

// TODO - 1) Change buildscript to remove raymath and unnecessary files such as rcamera and rgestures from project
// TODO - 2) Setup unity build?
// TODO - 3) Stop tracking Visual Studio projects & solution
// Note: rlgl requires FSQ shader so better to stick to textures module
// Realistically, get s3d working in raylib, then worry about builscript stuff

inline void S3D_SetPixel(Image* image, int x, int y, Color color)
{
	((Color*)image->data)[y * image->width + x] = color;
}

int main()
{
	InitWindow(768, 768, "Game");

	Image img = GenImageColor(GetScreenWidth(), GetScreenHeight(), RED);
	Texture tex = LoadTextureFromImage(img);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexture(tex, 0, 0, WHITE);
		EndDrawing();
	}

	UnloadTexture(tex);
	UnloadImage(img);

	CloseWindow();
	return 0;
}
