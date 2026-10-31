#include "S3D.cpp"

enum DemoType
{
	DEMO_GRADIENT,
	DEMO_CIRCLE,
	DEMO_SCREEN_SPACE,
	DEMO_ORTHO_PROJ,
	DEMO_SCREEN_NDC_ORTHO,
	DEMO_TYPE_COUNT
};

void InitApp(Renderer* renderer);
void QuitApp(Renderer* renderer);

//void Example1(Renderer* renderer);
//void Example2(Renderer* renderer);
//void Example3(Renderer* renderer);
//void Example4(Renderer* renderer);
//void Example5(Renderer* renderer);

int main()
{
	Renderer renderer{};
	InitApp(&renderer);

	Demo* demo = new Demo1;
	while (!WindowShouldClose())
	{
		//Example5(&renderer);
		demo->Update(renderer);
		ImageFlipVertical(&renderer.screen_image);

		BeginDrawing();
			UpdateTexture(renderer.screen_texture, renderer.screen_image.data);
			DrawTexture(renderer.screen_texture, 0, 0, WHITE);

			// This is actually really cool xD
			//Vector2 mouse_screen = GetMousePosition();
			//Vector2 mouse_ndc = S3D_ScreenToNDC(S3D_GetMousePosition(renderer.viewport), renderer.viewport);
			//Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
			//Vector2 mouse_clip = mouse_ndc * MatrixInvert(proj);
			//
			//DrawText(TextFormat("Screen space: %f %f", mouse_screen.x, mouse_screen.y), 10, 10, 20, RED);
			//DrawText(TextFormat("Clip space: %f %f", mouse_ndc.x, mouse_ndc.y), 10, 40, 20, ORANGE);
			//DrawText(TextFormat("Custom space: %f %f", mouse_clip.x, mouse_clip.y), 10, 80, 20, GOLD);
			//DrawFPS(700, 10);
		EndDrawing();
	}

	QuitApp(&renderer);
	return 0;
}

// Demo 2: NDC circle
void Example2(Renderer* renderer)
{
	Image& image = renderer->screen_image;
	for (int y = 0; y < image.height; y++)
	{
		for (int x = 0; x < image.width; x++)
		{
			Vector2 ndc = S3D_ScreenToNDC({ (float)x, (float)y }, renderer->viewport);
			float d = Vector2Length(ndc);
			Color color = ColorFromNormalized({ d, d, d, 1.0f });

			S3D_SetPixel(&image, x, y, color);
		}
	}
}

// Demo 3: Line in screen-space
void Example3(Renderer* renderer)
{
	Vector2 a = { GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f };
	Vector2 b = S3D_GetMousePosition(renderer->viewport);
	
	Image* image = &renderer->screen_image;
	S3D_ClearColor(image, BLACK);
	S3D_DrawLine(image, a.x, a.y, b.x, b.y, ORANGE, true);
}

// Demo 4: Line in orthographic projection
void Example4(Renderer* renderer)
{
	Vector3 a = Vector3Zeros;
	Vector3 b = { 100.0f, 100.0f, 0.0f };

	Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
	Vector3 a_clip = a * proj;
	Vector3 b_clip = b * proj;
	
	Vector2 a_screen = S3D_NDCToScreen({ a_clip.x, a_clip.y }, renderer->viewport);
	Vector2 b_screen = S3D_NDCToScreen({ b_clip.x, b_clip.y }, renderer->viewport);

	Image* image = &renderer->screen_image;
	S3D_ClearColor(image, BLACK);
	S3D_DrawLine(image, a_screen.x, a_screen.y, b_screen.x, b_screen.y, ORANGE);
}

// Demo 5: Mouse in NDC
void Example5(Renderer* renderer)
{
	Vector2 mouse_screen = S3D_GetMousePosition(renderer->viewport);
	Vector2 mouse_ndc = S3D_ScreenToNDC(mouse_screen, renderer->viewport);

	Image* image = &renderer->screen_image;
	S3D_ClearColor(image, BLACK);
	S3D_DrawLine(image, 384, 384, mouse_screen.x, mouse_screen.y, ORANGE);
}

void InitApp(Renderer* renderer)
{
	InitWindow(768, 768, "s3d-lite");

	renderer->viewport.x = 0.0f;
	renderer->viewport.y = 0.0f;
	renderer->viewport.width = GetScreenWidth() - 1.0f;   // 768 stores values 0..767
	renderer->viewport.height = GetScreenHeight() - 1.0f; // 768 stores values 0..767

	renderer->screen_image = GenImageColor(GetScreenWidth(), GetScreenHeight(), BLACK);
	renderer->screen_texture = LoadTextureFromImage(renderer->screen_image);
}

void QuitApp(Renderer* renderer)
{
	UnloadTexture(renderer->screen_texture);
	UnloadImage(renderer->screen_image);
	CloseWindow();
}

// OpenGL defines screen-space bottom-left as [0, 0], whereas Windows defines [0, 0] as top-left
// Flipping the image vertically before presentation is the most correct way to handle this.
// No need to invert Y in ndc-conversions this way. Just work in cartesian coordinates, then convert to Windows!
