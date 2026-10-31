#include "S3D.cpp"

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
			DrawFPS(700, 10);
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
