#include "S3D.cpp"

enum DemoType
{
	DEMO_01_GRADIENT,
	DEMO_02_CIRCLE,
	DEMO_03_SCREEN_SPACE,
	DEMO_04_ORTHO_PROJ,
	DEMO_05_SCREEN_NDC_ORTHO,
	DEMO_TYPE_COUNT
};

struct App
{
	Demo* demos[DEMO_TYPE_COUNT];
	int demo_index;

	Renderer renderer;
	Texture framebuffer;
};

void AppInit(App* app);
void AppQuit(App* app);

void AppDrawDemosList(App* app);

const char* GetDemoName(int demo_index);
const char* GetDemoNames();

int main()
{
	App app{};
	AppInit(&app);

	while (!WindowShouldClose())
	{
		Demo* demo = app.demos[app.demo_index];

		demo->Update(app.renderer);
		ImageFlipVertical(&app.renderer.framebuffer);

		BeginDrawing();
			UpdateTexture(app.framebuffer, app.renderer.framebuffer.data);
			DrawTexture(app.framebuffer, 0, 0, WHITE);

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

			AppDrawDemosList(&app);
		EndDrawing();
	}

	AppQuit(&app);
	return 0;
}

void AppInit(App* app)
{
	InitWindow(768, 768, "s3d-lite");

	{
		Renderer& renderer = app->renderer;
		renderer.viewport.x = 0.0f;
		renderer.viewport.y = 0.0f;
		renderer.viewport.width = GetScreenWidth() - 1.0f;   // 768 stores values 0..767
		renderer.viewport.height = GetScreenHeight() - 1.0f; // 768 stores values 0..767

		renderer.framebuffer = GenImageColor(GetScreenWidth(), GetScreenHeight(), BLACK);
		app->framebuffer = LoadTextureFromImage(renderer.framebuffer);
	}

	{
		Demo** demos = app->demos;
		demos[DEMO_01_GRADIENT] = new Demo1;
		demos[DEMO_02_CIRCLE] = new Demo2;
		demos[DEMO_03_SCREEN_SPACE] = new Demo3;
		demos[DEMO_04_ORTHO_PROJ] = new Demo4;
		demos[DEMO_05_SCREEN_NDC_ORTHO] = new Demo5;
	}

	app->demo_index = DEMO_TYPE_COUNT - 1;
	app->demos[app->demo_index]->Load(app->renderer);
	SetWindowTitle(GetDemoName(app->demo_index));
}

void AppQuit(App* app)
{
	app->demos[app->demo_index]->Unload(app->renderer);
	for (int i = 0; i < DEMO_TYPE_COUNT; i++)
	{
		delete app->demos[i];
	}

	UnloadTexture(app->framebuffer);
	UnloadImage(app->renderer.framebuffer);
	CloseWindow();
}

void AppDrawDemosList(App* app)
{
	static bool demo_select = false;
	if (IsKeyPressed(KEY_GRAVE)) demo_select = !demo_select;

	if (demo_select)
	{
		static int scroll = 0;
		int demo_index = app->demo_index;

		Rectangle rec;
		rec.width = 160.0f;
		rec.height = 100.0f;
		rec.x = 10.0f;
		rec.y = GetScreenHeight() - rec.height;
		GuiListView(rec, GetDemoNames(), &scroll, &demo_index);

		if (demo_index != -1 && demo_index != app->demo_index)
		{
			SetWindowTitle(GetDemoName(demo_index));

			app->demos[demo_index]->Unload(app->renderer);
			app->demo_index = demo_index;
			app->demos[demo_index]->Load(app->renderer);

			demo_select = false;
		}
	}
}

const char* GetDemoName(int demo_index)
{
	static int count = 0;
	static char** demo_names_split = TextSplit(GetDemoNames(), ';', &count);
	assert(count == DEMO_TYPE_COUNT);

	char* demo_name = demo_names_split[demo_index];
	return demo_name;
}

const char* GetDemoNames()
{
	static const char* demo_names =
		"01: Screen-Space Gradient;"
		"02: NDC Circle;"
		"03: Screen-Space Line;"
		"04: Orthographic Projection;"
		"05: Screen vs NDC vs Projection";
	
	return demo_names;
}

// OpenGL defines screen-space bottom-left as [0, 0], whereas Windows defines [0, 0] as top-left
// Flipping the image vertically before presentation is the most correct way to handle this.
// No need to invert Y in ndc-conversions this way. Just work in cartesian coordinates, then convert to Windows!
