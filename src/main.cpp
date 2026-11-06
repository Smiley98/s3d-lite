#include "S3D.cpp"

enum DemoType
{
	DEMO_01_GRADIENT,
	DEMO_02_CIRCLE,
	DEMO_03_SCREEN_SPACE,
	DEMO_04_ORTHO_PROJ,
	DEMO_05_SCREEN_NDC_ORTHO,
	DEMO_06_SHAPES_TEST,
	DEMO_07_WIREFRAMES,
	DEMO_08_WIREFRAMES_INDEXED,
	DEMO_09_WIREFRAMES_INDEXED_ORTHOGRAPHIC,
	DEMO_10_WIREFRAMES_INDEXED_PERSPECTIVE,
	DEMO_11_WIREFRAMES_MESH,
	DEMO_12_SOLAR_SYSTEM,
	DEMO_13_BARYCENTRIC_COORDINATES,
	DEMO_TYPE_COUNT
};

struct App
{
	Demo* demos[DEMO_TYPE_COUNT];
	int demo_index;

	S3D_Renderer renderer;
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
		demo->Update(&app.renderer);
		ImageFlipVertical(&app.renderer.color_buffer);

		BeginDrawing();
			ClearBackground(BLACK);
			UpdateTexture(app.framebuffer, app.renderer.color_buffer.data);
			DrawTexture(app.framebuffer, 0, 0, WHITE);
			demo->Draw(&app.renderer);
			AppDrawDemosList(&app);
			DrawFPS(680, 10);
		EndDrawing();
	}

	AppQuit(&app);
	return 0;
}

void AppInit(App* app)
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(768, 768, "s3d-lite");
	SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

	{
		S3D_Renderer& renderer = app->renderer;
		renderer.width = GetScreenWidth();
		renderer.height = GetScreenHeight();

		renderer.color_buffer = GenImageColor(renderer.width, renderer.height, BLACK);
		renderer.depth_buffer = GenImageColor(renderer.width, renderer.height, BLANK);
		
		app->framebuffer = LoadTextureFromImage(renderer.color_buffer);
	}

	{
		Demo** demos = app->demos;
		demos[DEMO_01_GRADIENT] = new Demo1;
		demos[DEMO_02_CIRCLE] = new Demo2;
		demos[DEMO_03_SCREEN_SPACE] = new Demo3;
		demos[DEMO_04_ORTHO_PROJ] = new Demo4;
		demos[DEMO_05_SCREEN_NDC_ORTHO] = new Demo5;
		demos[DEMO_06_SHAPES_TEST] = new Demo6;
		demos[DEMO_07_WIREFRAMES] = new Demo7;
		demos[DEMO_08_WIREFRAMES_INDEXED] = new Demo8;
		demos[DEMO_09_WIREFRAMES_INDEXED_ORTHOGRAPHIC] = new Demo9;
		demos[DEMO_10_WIREFRAMES_INDEXED_PERSPECTIVE] = new Demo10;
		demos[DEMO_11_WIREFRAMES_MESH] = new Demo11;
		demos[DEMO_12_SOLAR_SYSTEM] = new Demo12;
		demos[DEMO_13_BARYCENTRIC_COORDINATES] = new Demo13;
	}

	app->demo_index = DEMO_TYPE_COUNT - 1;
	app->demos[app->demo_index]->Load(&app->renderer);
	SetWindowTitle(GetDemoName(app->demo_index));
}

void AppQuit(App* app)
{
	app->demos[app->demo_index]->Unload(&app->renderer);
	for (int i = 0; i < DEMO_TYPE_COUNT; i++)
	{
		delete app->demos[i];
	}

	UnloadTexture(app->framebuffer);
	UnloadImage(app->renderer.color_buffer);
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

			app->demos[demo_index]->Unload(&app->renderer);
			app->demo_index = demo_index;
			app->demos[demo_index]->Load(&app->renderer);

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
		"05: Screen vs NDC vs Projection;"
		"06: Rasterized Shapes Test;"
		"07: Wireframes;"
		"08: Wireframes Indexed;"
		"09: Wireframes Indexed Orthographic;"
		"10: Wireframes Indexed Perspective;"
		"11: Wireframes Mesh;"
		"12: Solar System;"
		"13: Barycentric Coordinates";
	
	return demo_names;
}
