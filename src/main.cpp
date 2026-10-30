#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>
#include <cassert>

// TODO - 1) Change buildscript to remove raymath and unnecessary files such as rcamera and rgestures from project
// TODO - 2) Setup unity build?
// TODO - 3) Stop tracking Visual Studio projects & solution
// Note: rlgl requires FSQ shader so better to stick to textures module
// Realistically, get s3d working in raylib, then worry about builscript stuff

inline void S3D_SetPixel(Image* image, int x, int y, Color color)
{
	if (x < 0 || x >= image->width || y < 0 || y >= image->height) return;
	((Color*)image->data)[y * image->width + x] = color;
}

inline void S3D_DrawLine(Image* image, int x0, int y0, int x1, int y1, Color color)
{
	// Clamping produces artifacts, and clipping correctly is more work than the remainder of all of rasterization ;)
	// Just render without clipping and do a bounds-check on SetPixel.
}

inline Vector2 NDCToScreen(Vector2 ndc, Rectangle viewport)
{
	Vector2 screen;
	screen.x = (ndc.x + 1.0f) * (viewport.width  / 2.0f) + viewport.x;
	screen.y = (ndc.y + 1.0f) * (viewport.height / 2.0f) + viewport.y;
	return screen;
}

inline Vector2 ScreenToNDC(Vector2 screen, Rectangle viewport)
{
	Vector2 ndc;
	ndc.x = (screen.x - viewport.x) / (viewport.width  / 2.0f) - 1.0f;
	ndc.y = (screen.y - viewport.y) / (viewport.height / 2.0f) - 1.0f;
	return ndc;
}

struct App
{
	Rectangle viewport;
	Image screen_image;
	Texture screen_texture;
};

void InitApp(App* app);
void QuitApp(App* app);

void Example1(App* app);
void Example2(App* app);

int main()
{
	App app{};
	InitApp(&app);

	while (!WindowShouldClose())
	{
		Example1(&app);
		UpdateTexture(app.screen_texture, app.screen_image.data);

		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexture(app.screen_texture, 0, 0, WHITE);
		EndDrawing();
		rlVertex3f(1.0f, 2.0f, 3.0f);
	}

	QuitApp(&app);
	return 0;
}

// Example 1: screen-space gradient
void Example1(App* app)
{
	Image& image = app->screen_image;
	for (int y = 0; y < image.height; y++)
	{
		for (int x = 0; x < image.width; x++)
		{
			float u = x / (float)image.width;
			float v = y / (float)image.height;
			Color color = ColorFromNormalized({ u, v, 0.0f, 1.0f });
	
			S3D_SetPixel(&image, x, y, color);
		}
	}
}

// Example 2: NDC circle
void Example2(App* app)
{
	Image& image = app->screen_image;
	for (int y = 0; y < image.height; y++)
	{
		for (int x = 0; x < image.width; x++)
		{
			Vector2 ndc = ScreenToNDC({ (float)x, (float)y }, app->viewport);
			float d = Vector2Length(ndc);
			Color color = ColorFromNormalized({ d, d, d, 1.0f });

			S3D_SetPixel(&image, x, y, color);
		}
	}
}

// Example 3: screen-space lines
// Example 4: custom ortho projection lines???
void Example3(App* app)
{
	Image& image = app->screen_image;
	for (int y = 0; y < image.height; y++)
	{
		for (int x = 0; x < image.width; x++)
		{
			Vector2 ndc = ScreenToNDC({ (float)x, (float)y }, app->viewport);
			float d = Vector2Length(ndc);
			Color color = ColorFromNormalized({ d, d, d, 1.0f });

			S3D_SetPixel(&image, x, y, color);
		}
	}
}

void InitApp(App* app)
{
	InitWindow(768, 768, "s3d-lite");

	app->viewport.x = 0.0f;
	app->viewport.y = 0.0f;
	app->viewport.width = GetScreenWidth();
	app->viewport.height = GetScreenHeight();

	app->screen_image = GenImageColor(GetScreenWidth(), GetScreenHeight(), RED);
	app->screen_texture = LoadTextureFromImage(app->screen_image);
}

void QuitApp(App* app)
{
	UnloadTexture(app->screen_texture);
	UnloadImage(app->screen_image);
	CloseWindow();
}
