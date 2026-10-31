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
	screen.x = (ndc.x + 1.0f) * (viewport.width / 2.0f) + viewport.x;
	screen.y = (ndc.y + 1.0f) * (viewport.height / 2.0f) + viewport.y;
	return screen;
}

inline Vector2 S3D_ScreenToNDC(Vector2 screen, Rectangle viewport)
{
	Vector2 ndc;
	ndc.x = (screen.x - viewport.x) / (viewport.width / 2.0f) - 1.0f;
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