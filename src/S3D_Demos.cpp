class Demo
{
public:
	virtual void Load(Renderer* renderer) {}
	virtual void Unload(Renderer* renderer) {}

	virtual void Update(Renderer* renderer) {}
	virtual void Draw(const Renderer& renderer) const {}
};

// Screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(Renderer* renderer) final
	{
		Image& image = renderer->color_buffer;

		for (int y = 0; y < image.height; y++)
		{
			for (int x = 0; x < image.width; x++)
			{
				float u = x / (float)(image.width  - 1);
				float v = y / (float)(image.height - 1);
				Color color = ColorFromNormalized({ u, v, 0.0f, 1.0f });

				S3D_SetPixel(renderer, x, y, color);
			}
		}
	}
};

// NDC circle
class Demo2 : public Demo
{
public:
	void Update(Renderer* renderer) final
	{
		Image& image = renderer->color_buffer;
		for (int y = 0; y < image.height; y++)
		{
			for (int x = 0; x < image.width; x++)
			{
				Vector2 ndc = S3D_ScreenToNDC({ (float)x, (float)y }, renderer->viewport);
				float d = Vector2Length(ndc);
				Color color = ColorFromNormalized({ d, d, d, 1.0f });

				S3D_SetPixel(renderer, x, y, color);
			}
		}
	}
};

// Line in screen-space
class Demo3 : public Demo
{
public:
	void Update(Renderer* renderer) final
	{
		Vector2 a = { GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f };
		Vector2 b = S3D_GetMousePosition(renderer->viewport);

		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLine(renderer, a.x, a.y, b.x, b.y, ORANGE);
	}
};

// Line in orthographic projection
class Demo4 : public Demo
{
public:
	void Update(Renderer* renderer) final
	{
		Vector3 a = Vector3Zeros;
		Vector3 b = { 100.0f, 100.0f, 0.0f };

		Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
		Vector3 a_clip = a * proj;
		Vector3 b_clip = b * proj;

		Vector2 a_screen = S3D_NDCToScreen({ a_clip.x, a_clip.y }, renderer->viewport);
		Vector2 b_screen = S3D_NDCToScreen({ b_clip.x, b_clip.y }, renderer->viewport);

		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLine(renderer, a_screen.x, a_screen.y, b_screen.x, b_screen.y, ORANGE);
	}
};

// Mouse in different coordinate systems
class Demo5 : public Demo
{
public:
	void Update(Renderer* renderer) final
	{
		Vector2 mouse_screen = S3D_GetMousePosition(renderer->viewport);

		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLine(renderer, 384, 384, mouse_screen.x, mouse_screen.y, ORANGE);
	}

	void Draw(const Renderer& renderer) const final
	{
		Vector2 mouse_screen = GetMousePosition();
		Vector2 mouse_ndc = S3D_ScreenToNDC(S3D_GetMousePosition(renderer.viewport), renderer.viewport);
		Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
		Vector2 mouse_clip = mouse_ndc * MatrixInvert(proj);
		
		DrawText(TextFormat("Screen space: %f %f", mouse_screen.x, mouse_screen.y), 10, 10, 20, RED);
		DrawText(TextFormat("Clip space: %f %f", mouse_ndc.x, mouse_ndc.y), 10, 40, 20, ORANGE);
		DrawText(TextFormat("Custom space: %f %f", mouse_clip.x, mouse_clip.y), 10, 80, 20, GOLD);
	}
};

// Lab 3: Shape rendering
class Demo6 : public Demo
{
public:
	void Update(Renderer* renderer) final
	{
		Vector2 mouse = S3D_GetMousePosition(renderer->viewport);
		Rectangle vp = renderer->viewport;

		Rectangle center_rec;
		center_rec.width = 20.0f;
		center_rec.height = 20.0f;
		center_rec.x = vp.width  * 0.5f - center_rec.width * 0.5f;
		center_rec.y = vp.height * 0.5f - center_rec.height * 0.5f;

		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLineX(renderer, 0, 100, vp.width, RED);
		S3D_DrawLineY(renderer, 100, 0, vp.height, GREEN);
		S3D_DrawRectangle(renderer, center_rec, ORANGE);
		S3D_DrawRectangleLines(renderer, center_rec, RED);
		S3D_DrawLine(renderer, vp.width * 0.5f, vp.height * 0.5f, mouse.x, mouse.y, GOLD);

		float radius = 5.0f;
		if (S3D_CheckViewportContainsCircle(renderer, mouse, radius))
		{
			S3D_DrawCircle(renderer, mouse, radius, GOLD);
			S3D_DrawCircleLines(renderer, mouse, radius, RED);
		}
	}
};
