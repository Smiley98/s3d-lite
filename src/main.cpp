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
	((Color*)image->data)[y * image->width + x] = color;
}

inline void S3D_SetPixelSafe(Image* image, int x, int y, Color color)
{
	if (x < 0 || x >= image->width || y < 0 || y >= image->height)
		return;

	((Color*)image->data)[y * image->width + x] = color;
}

inline void S3D_DrawLine(Image* image, int x0, int y0, int x1, int y1, Color color, bool safe = false)
{
	int dx = x1 - x0;
	int dy = y1 - y0;

	int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	float x_step = dx / (float)steps;
	float y_step = dy / (float)steps;

	float x = x0;
	float y = y0;

	if (safe)
	{
		for (int i = 0; i <= steps; i++)
		{
			S3D_SetPixelSafe(image, x, y, color);
			x += x_step;
			y += y_step;
		}
	}
	else
	{
		for (int i = 0; i <= steps; i++)
		{
			S3D_SetPixel(image, x, y, color);
			x += x_step;
			y += y_step;
		}
	}
}

inline void S3D_ClearColor(Image* image, Color color)
{
	for (int y = 0; y < image->height; y++)
	{
		for (int x = 0; x < image->width; x++)
		{
			S3D_SetPixel(image, x, y, color);
		}
	}
}

inline Vector2 S3D_NDCToScreen(Vector2 ndc, Rectangle viewport)
{
	Vector2 screen;
	screen.x = (ndc.x + 1.0f) * (viewport.width  / 2.0f) + viewport.x;
	screen.y = (ndc.y + 1.0f) * (viewport.height / 2.0f) + viewport.y;
	return screen;
}

inline Vector2 S3D_ScreenToNDC(Vector2 screen, Rectangle viewport)
{
	Vector2 ndc;
	ndc.x = (screen.x - viewport.x) / (viewport.width  / 2.0f) - 1.0f;
	ndc.y = (screen.y - viewport.y) / (viewport.height / 2.0f) - 1.0f;
	return ndc;
}

inline Vector2 S3D_ClampToViewport(Vector2 screen, Rectangle viewport)
{
	screen = Vector2Clamp(screen, { viewport.x, viewport.y }, { viewport.width, viewport.height });
	return screen;
}

inline Vector2 S3D_GetMousePosition(Rectangle viewport)
{
	Vector2 mouse = S3D_ClampToViewport(GetMousePosition(), viewport);
	mouse.y = viewport.height - mouse.y;
	return mouse;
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
void Example3(App* app);
void Example4(App* app);
void Example5(App* app);

int main()
{
	App app{};
	InitApp(&app);

	while (!WindowShouldClose())
	{
		Example5(&app);
		ImageFlipVertical(&app.screen_image);

		BeginDrawing();
			UpdateTexture(app.screen_texture, app.screen_image.data);
			DrawTexture(app.screen_texture, 0, 0, WHITE);

			// This is actually really cool xD
			Vector2 mouse_screen = GetMousePosition();
			Vector2 mouse_ndc = S3D_ScreenToNDC(S3D_GetMousePosition(app.viewport), app.viewport);
			Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
			Vector2 mouse_clip = mouse_ndc * MatrixInvert(proj);

			DrawText(TextFormat("Screen space: %f %f", mouse_screen.x, mouse_screen.y), 10, 10, 20, RED);
			DrawText(TextFormat("Clip space: %f %f", mouse_ndc.x, mouse_ndc.y), 10, 40, 20, ORANGE);
			DrawText(TextFormat("Custom space: %f %f", mouse_clip.x, mouse_clip.y), 10, 80, 20, GOLD);
		EndDrawing();
	}

	QuitApp(&app);
	return 0;
}

// Example 1: screen-space gradient
void Example1(App* app)
{
	// Get students to note the difference between RG-gradient in Shadertoy vs S3D
	// (Windows screen-space vs OpenGL screen-space, ask them how to fix it [answer: flip image vertically])!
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
			Vector2 ndc = S3D_ScreenToNDC({ (float)x, (float)y }, app->viewport);
			float d = Vector2Length(ndc);
			Color color = ColorFromNormalized({ d, d, d, 1.0f });

			S3D_SetPixel(&image, x, y, color);
		}
	}
}

// Example 3: Line in screen-space
void Example3(App* app)
{
	Vector2 a = { GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f };
	Vector2 b = S3D_GetMousePosition(app->viewport);
	
	Image* image = &app->screen_image;
	S3D_ClearColor(image, BLACK);
	S3D_DrawLine(image, a.x, a.y, b.x, b.y, ORANGE, true);
}

// Example 4: Line in orthographic projection
void Example4(App* app)
{
	Vector3 a = Vector3Zeros;
	Vector3 b = { 100.0f, 100.0f, 0.0f };

	Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
	Vector3 a_clip = a * proj;
	Vector3 b_clip = b * proj;
	
	Vector2 a_screen = S3D_NDCToScreen({ a_clip.x, a_clip.y }, app->viewport);
	Vector2 b_screen = S3D_NDCToScreen({ b_clip.x, b_clip.y }, app->viewport);

	Image* image = &app->screen_image;
	S3D_ClearColor(image, BLACK);
	S3D_DrawLine(image, a_screen.x, a_screen.y, b_screen.x, b_screen.y, ORANGE);
}

// Example 5: Mouse in NDC
void Example5(App* app)
{
	Vector2 mouse_screen = S3D_GetMousePosition(app->viewport);
	Vector2 mouse_ndc = S3D_ScreenToNDC(mouse_screen, app->viewport);

	Image* image = &app->screen_image;
	S3D_ClearColor(image, BLACK);
	S3D_DrawLine(image, 384, 384, mouse_screen.x, mouse_screen.y, ORANGE);
}

void InitApp(App* app)
{
	InitWindow(768, 768, "s3d-lite");

	app->viewport.x = 0.0f;
	app->viewport.y = 0.0f;
	app->viewport.width = GetScreenWidth() - 1.0f;   // 768 stores values 0..767
	app->viewport.height = GetScreenHeight() - 1.0f; // 768 stores values 0..767

	app->screen_image = GenImageColor(GetScreenWidth(), GetScreenHeight(), BLACK);
	app->screen_texture = LoadTextureFromImage(app->screen_image);
}

void QuitApp(App* app)
{
	UnloadTexture(app->screen_texture);
	UnloadImage(app->screen_image);
	CloseWindow();
}

// OpenGL defines screen-space bottom-left as [0, 0], whereas Windows defines [0, 0] as top-left
// Flipping the image vertically before presentation is the most correct way to handle this.
// No need to invert Y in ndc-conversions this way. Just work in cartesian coordinates, then convert to Windows!
