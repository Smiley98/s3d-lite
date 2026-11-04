class Demo
{
public:
	virtual void Load(S3D_Renderer* renderer) {}
	virtual void Unload(S3D_Renderer* renderer) {}

	virtual void Update(S3D_Renderer* renderer) {}
	virtual void Draw(S3D_Renderer* renderer) {}
};

// Screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		for (int y = 0; y < renderer->height; y++)
		{
			for (int x = 0; x < renderer->width; x++)
			{
				float u = x / (float)(renderer->width  - 1);
				float v = y / (float)(renderer->height - 1);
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
	void Update(S3D_Renderer* renderer) final
	{
		for (int y = 0; y < renderer->height; y++)
		{
			for (int x = 0; x < renderer->width; x++)
			{
				float d = Vector3Length(S3D_ScreenToNDC(renderer, { x, y }));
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
	void Update(S3D_Renderer* renderer) final
	{
		Vector2i mouse = S3D_GetMousePosition(renderer);
		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLine(renderer, renderer->width / 2, renderer->height / 2, mouse.x, mouse.y, ORANGE, RED);
	}
};

// Line in orthographic projection
class Demo4 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		Vector3 a = Vector3Zeros;
		Vector3 b = { 100.0f, 100.0f, 0.0f };

		Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
		Vector3 a_clip = a * proj;
		Vector3 b_clip = b * proj;

		Vector2i a_screen = S3D_NDCToScreen(renderer, a_clip);
		Vector2i b_screen = S3D_NDCToScreen(renderer, b_clip);

		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLine(renderer, a_screen.x, a_screen.y, b_screen.x, b_screen.y, ORANGE, RED);
	}
};

// Mouse in different coordinate systems
class Demo5 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		Vector2i mouse_screen = S3D_GetMousePosition(renderer);

		S3D_ClearColor(renderer, BLACK);
		S3D_DrawLine(renderer, 384, 384, mouse_screen.x, mouse_screen.y, ORANGE, RED);
	}

	void Draw(S3D_Renderer* renderer) final
	{
		Vector2 mouse_screen = GetMousePosition();
		Vector3 mouse_ndc = S3D_ScreenToNDC(renderer, S3D_GetMousePosition(renderer));
		Matrix proj = MatrixOrtho(-500.0f, 500.0f, -500.0f, 500.0f, -1.0f, 1.0f);
		Vector3 mouse_clip = mouse_ndc * MatrixInvert(proj);
		
		DrawText(TextFormat("Screen space: %f %f", mouse_screen.x, mouse_screen.y), 10, 10, 20, RED);
		DrawText(TextFormat("Clip space: %f %f", mouse_ndc.x, mouse_ndc.y), 10, 40, 20, ORANGE);
		DrawText(TextFormat("Custom space: %f %f", mouse_clip.x, mouse_clip.y), 10, 80, 20, GOLD);
	}
};

// Lab 3: Shape rendering
class Demo6 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		Vector2i mouse = S3D_GetMousePosition(renderer);

		S3D_Rectangle center_rec;
		center_rec.min.x = renderer->width  / 2 - 20;
		center_rec.min.y = renderer->height / 2 - 20;
		center_rec.max.x = renderer->width  / 2 + 20;
		center_rec.max.y = renderer->height / 2 + 20;

		S3D_ClearColor(renderer, BLACK);

		S3D_DrawLineX(renderer, 100, 0, renderer->width - 1, RED);
		S3D_DrawLineY(renderer, 100, 0, renderer->height - 1, GREEN);
		
		S3D_DrawRectangle(renderer, center_rec, ORANGE);
		S3D_DrawRectangleLines(renderer, center_rec, RED);
		S3D_DrawLine(renderer, renderer->width / 2, renderer->height / 2, mouse.x, mouse.y, ORANGE, RED);
		
		int radius = 5;
		if (S3D_CheckScreenContainsCircle(renderer, mouse.x, mouse.y, radius))
		{
			S3D_DrawCircle(renderer, mouse.x, mouse.y, radius, GOLD);
			S3D_DrawCircleLines(renderer, mouse.x, mouse.y, radius, RED);
		}
	}
};

// Wireframes
class Demo7 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		positions.resize(3);
		positions[0] = {  0.5f, -0.5f, 0.0f };
		positions[1] = {  0.0f,  0.5f, 0.0f };
		positions[2] = { -0.5f, -0.5f, 0.0f };
	}

	void Unload(S3D_Renderer* renderer) final
	{
		positions.clear();
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_DrawTriangleWireframes(renderer, positions[0], positions[1], positions[2], RED);
	}

private:
	std::vector<Vector3> positions;
};

// Wireframes indexed
class Demo8 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		positions.resize(4);
		positions[0] = {  0.75f, -0.75f, 0.0f }; // bottom-right
		positions[1] = {  0.75f,  0.75f, 0.0f }; // top-right
		positions[2] = { -0.75f,  0.75f, 0.0f }; // top-left
		positions[3] = { -0.75f, -0.75f, 0.0f }; // bottom-left

		indices.resize(6);
		indices[0] = 0;
		indices[1] = 1;
		indices[2] = 2;
		indices[3] = 2;
		indices[4] = 3;
		indices[5] = 0;
	}

	void Unload(S3D_Renderer* renderer) final
	{
		indices.clear();
		positions.clear();
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		for (size_t i = 0; i < indices.size(); i += 3)
		{
			Vector3 v0 = positions[indices[i + 0]];
			Vector3 v1 = positions[indices[i + 1]];
			Vector3 v2 = positions[indices[i + 2]];
			S3D_DrawTriangleWireframes(renderer, v0, v1, v2, RED);
		}
	}

private:
	std::vector<Vector3> positions;
	std::vector<uint16_t> indices;
};

// Wireframes indexed orthographic
class Demo9 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		positions.resize(4);
		positions[0] = { 0.75f,  -0.75f, 0.0f }; // bottom-right
		positions[1] = { 0.75f,   0.75f, 0.0f }; // top-right
		positions[2] = { -0.75f,  0.75f, 0.0f }; // top-left
		positions[3] = { -0.75f, -0.75f, 0.0f }; // bottom-left

		indices.resize(6);
		indices[0] = 0;
		indices[1] = 1;
		indices[2] = 2;
		indices[3] = 2;
		indices[4] = 3;
		indices[5] = 0;
	}

	void Unload(S3D_Renderer* renderer) final
	{
		indices.clear();
		positions.clear();
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		Matrix world = MatrixRotateY(GetTime() * 100.0f * DEG2RAD) * MatrixTranslate(0.0f, 0.0f, 5.0f * sinf(GetTime()));
		Matrix view = MatrixLookAt(Vector3UnitZ * 10.0f, Vector3Zeros, Vector3UnitY);
		Matrix proj = MatrixOrtho(-10.0f, 10.0f, -10.0f, 10.0f, 0.01f, 100.0f);
		Matrix mvp = world * view * proj;

		for (size_t i = 0; i < indices.size(); i += 3)
		{
			Vector3 p0 = positions[indices[i + 0]] * mvp;
			Vector3 p1 = positions[indices[i + 1]] * mvp;
			Vector3 p2 = positions[indices[i + 2]] * mvp;
			S3D_DrawTriangleWireframes(renderer, p0, p1, p2, RED);
		}
	}

private:
	std::vector<Vector3> positions;
	std::vector<uint16_t> indices;
};

// Wireframes indexed perspective
class Demo10 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		positions.resize(4);
		positions[0] = { 0.75f,  -0.75f, 0.0f }; // bottom-right
		positions[1] = { 0.75f,   0.75f, 0.0f }; // top-right
		positions[2] = { -0.75f,  0.75f, 0.0f }; // top-left
		positions[3] = { -0.75f, -0.75f, 0.0f }; // bottom-left

		indices.resize(6);
		indices[0] = 0;
		indices[1] = 1;
		indices[2] = 2;
		indices[3] = 2;
		indices[4] = 3;
		indices[5] = 0;
	}

	void Unload(S3D_Renderer* renderer) final
	{
		indices.clear();
		positions.clear();
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		Matrix world = MatrixRotateY(GetTime() * 100.0f * DEG2RAD)* MatrixTranslate(0.0f, 0.0f, 5.0f * sinf(GetTime()));
		Matrix view = MatrixLookAt(Vector3UnitZ * 10.0f, Vector3Zeros, Vector3UnitY);
		Matrix proj = MatrixPerspective(75.0f * DEG2RAD, 1.0f, 0.01f, 100.0f);
		Matrix mvp = world * view * proj;

		for (size_t i = 0; i < indices.size(); i += 3)
		{
			Vector3 p0 = MatrixPerspectiveDivide(positions[indices[i + 0]], mvp);
			Vector3 p1 = MatrixPerspectiveDivide(positions[indices[i + 1]], mvp);
			Vector3 p2 = MatrixPerspectiveDivide(positions[indices[i + 2]], mvp);
			S3D_DrawTriangleWireframes(renderer, p0, p1, p2, RED);
		}
	}

private:
	std::vector<Vector3> positions;
	std::vector<uint16_t> indices;
};

// Wireframe mesh
class Demo11 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		// Show plane to illustrate similar vertices, then show sphere for wow-factor!
		//S3D_LoadMeshPlane(&mesh);
		S3D_LoadMeshSphere(&mesh);
		colors.resize(mesh.positions.size());
		for (size_t i = 0; i < colors.size(); i++)
			colors[i] = ColorRandomRGB();
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&mesh);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		Matrix world = MatrixScale(5.0f, 5.0f, 5.0f) * MatrixRotateY(GetTime() * 100.0f * DEG2RAD) * MatrixRotateZ(GetTime() * 100.0f * DEG2RAD);
		Matrix view = MatrixLookAt(Vector3UnitZ * 10.0f, Vector3Zeros, Vector3UnitY);
		Matrix proj = MatrixPerspective(75.0f * DEG2RAD, 1.0f, 0.01f, 100.0f);
		Matrix mvp = world * view * proj;

		for (size_t i = 0; i < mesh.indices.size(); i += 3)
		{
			Vector3 p0 = MatrixPerspectiveDivide(mesh.positions[mesh.indices[i + 0]], mvp);
			Vector3 p1 = MatrixPerspectiveDivide(mesh.positions[mesh.indices[i + 1]], mvp);
			Vector3 p2 = MatrixPerspectiveDivide(mesh.positions[mesh.indices[i + 2]], mvp);
			Color c0 = colors[mesh.indices[i + 0]];
			Color c1 = colors[mesh.indices[i + 1]];
			Color c2 = colors[mesh.indices[i + 2]];
			S3D_DrawTriangleWireframes(renderer, p0, p1, p2, c0, c1, c2);
		}
	}

private:
	S3D_Mesh mesh;
	std::vector<Color> colors;
};

// Solar system
class Demo12 : public Demo
{
public:
	void DrawPlanet(S3D_Renderer* renderer, Matrix world, Color color)
	{
		Matrix mvp = world * view * proj;
		for (size_t i = 0; i < sphere.indices.size(); i += 3)
		{
			Vector3 p0 = MatrixPerspectiveDivide(sphere.positions[sphere.indices[i + 0]], mvp);
			Vector3 p1 = MatrixPerspectiveDivide(sphere.positions[sphere.indices[i + 1]], mvp);
			Vector3 p2 = MatrixPerspectiveDivide(sphere.positions[sphere.indices[i + 2]], mvp);
			S3D_DrawTriangleWireframes(renderer, p0, p1, p2, color);
		}
	}

	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshSphere(&sphere);
		view = MatrixLookAt(Vector3UnitZ * 10.0f, Vector3Zeros, Vector3UnitY);
		proj = MatrixPerspective(75.0f * DEG2RAD, 1.0f, 0.01f, 100.0f);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&sphere);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		Matrix world = MatrixScale(5.0f, 5.0f, 5.0f) * MatrixRotateY(GetTime() * 100.0f * DEG2RAD) * MatrixRotateZ(GetTime() * 100.0f * DEG2RAD);
		DrawPlanet(renderer, world, YELLOW);
	}

private:
	Matrix view;
	Matrix proj;

	S3D_Mesh sphere;
};
