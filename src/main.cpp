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

/*
static bool sw_line_clip_and_project(sw_vertex_t *v0, sw_vertex_t *v1)
{
	if (!sw_line_clip(v0, v1)) return false;

	// Convert clip coordinates to NDC
	v0->position[3] = sw_rcp(v0->position[3]);
	v1->position[3] = sw_rcp(v1->position[3]);
	for (int i = 0; i < 3; i++)
	{
		v0->position[i] *= v0->position[3];
		v1->position[i] *= v1->position[3];
	}

	// Convert NDC coordinates to screen space
	sw_project_ndc_to_screen(v0->position);
	sw_project_ndc_to_screen(v1->position);

	// NDC +1.0 projects to exactly (width + 0.5f), which truncates out of bounds
	// The clamp is at most 0.5px on a boundary endpoint, it's visually imperceptible
	v0->position[0] = sw_clamp(v0->position[0], 0.0f, (float)(RLSW.colorBuffer->width  - 1) + 0.5f);
	v0->position[1] = sw_clamp(v0->position[1], 0.0f, (float)(RLSW.colorBuffer->height - 1) + 0.5f);
	v1->position[0] = sw_clamp(v1->position[0], 0.0f, (float)(RLSW.colorBuffer->width  - 1) + 0.5f);
	v1->position[1] = sw_clamp(v1->position[1], 0.0f, (float)(RLSW.colorBuffer->height - 1) + 0.5f);

	return true;
}

	RLSW.vpSize[0] = width;
	RLSW.vpSize[1] = height;

	RLSW.vpHalf[0] = width/2.0f;
	RLSW.vpHalf[1] = height/2.0f;

	RLSW.vpCenter[0] = (float)x + RLSW.vpHalf[0];
	RLSW.vpCenter[1] = (float)y + RLSW.vpHalf[1];
*/
//static inline void NDCToScreen(Vector3 ndc, int vw, int vh, int* sx, int* sy)
//{
//	*sx = (int)((ndc.x + 1.0f) * 0.5f * vw);
//	*sy = (int)((1.0f - ndc.y) * 0.5f * vh);   // flipped: NDC +y is up, screen +y is down
//}

static inline Vector2 NDCToScreen(Vector2 ndc, Rectangle viewport)
{
	Vector2 screen;
	screen.x = (ndc.x + 1.0f) * (viewport.width  / 2.0f) + viewport.x;
	screen.y = (ndc.y + 1.0f) * (viewport.height / 2.0f) + viewport.y;
	return screen;
}

static inline Vector2 ScreenToNDC(Vector2 screen, Rectangle viewport)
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
		Example2(&app);
		UpdateTexture(app.screen_texture, app.screen_image.data);

		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexture(app.screen_texture, 0, 0, WHITE);
		EndDrawing();
	}

	QuitApp(&app);
	return 0;
}

// Example 1: screen-space
void Example1(App* app)
{
	Image& image = app->screen_image;
	for (int y = 0; y < image.height; y++)
	{
		for (int x = 0; x < image.width; x++)
		{
			Vector2 ndc = ScreenToNDC({ (float)x, (float)y }, app->viewport);
			float u = ndc.x * 0.5f + 0.5f;
			float v = ndc.y * 0.5f + 0.5f;
			Color color = ColorFromNormalized({ u, v, 0.0f, 1.0f });
	
			S3D_SetPixel(&image, x, y, color);
		}
	}
}

// Example 2: NDC
void Example2(App* app)
{
	Image& image = app->screen_image;
	for (int y = 0; y < image.height; y++)
	{
		for (int x = 0; x < image.width; x++)
		{
			Vector2 ndc = ScreenToNDC({ (float)x, (float)y }, app->viewport);
			Color color = ColorFromNormalized({ ndc.x, ndc.y, 0.0f, 1.0f });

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
