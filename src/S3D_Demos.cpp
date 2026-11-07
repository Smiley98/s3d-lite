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
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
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
				// ColorFromNormalized will overflow unless we clamp!
				float d = fminf(Vector3Length(S3D_ScreenToNDC(renderer, { x, y })), 1.0f);
				Color color = ColorFromNormalized({ d, d, d, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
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
		//S3D_LoadMeshPlane(&mesh);
		//S3D_LoadMeshSphere(&mesh);
		S3D_LoadMeshObj(&mesh, "./assets/meshes/head.obj");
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

		static bool use_color_buffer = false;
		if (IsKeyPressed(KEY_C)) use_color_buffer = !use_color_buffer;

		if (use_color_buffer)
			S3D_DrawMeshWireframesColor(renderer, mesh, mvp, colors);
		else
			S3D_DrawMeshWireframes(renderer, mesh, mvp, RED);
	}

private:
	S3D_Mesh mesh;
	std::vector<Color> colors;
};

// Solar system
class Demo12 : public Demo
{
public:
	void Load(S3D_Renderer* renderer) final
	{
		// Sun
		planets[0].radius = 5.0f;
		planets[0].speed_rotation = 1.0f / 48.0f;
		planets[0].speed_orbit = 0.0f;
		planets[0].position = Vector3Zeros;
		planets[0].color = ColorFromNormalized({ 0.97f, 0.38f, 0.09f, 1.0f });

		// Mercury
		planets[1].radius = 0.5f;
		planets[1].speed_rotation = 1.0f / 117.4f;
		planets[1].speed_orbit = 1.0f / 0.5f;
		planets[1].position = Vector3UnitX * 10.0f;
		planets[1].color = ColorFromNormalized({ 0.45f, 0.07f, 0.006f, 1.0f });

		// Venus
		planets[2].radius = 1.0f;
		planets[2].speed_rotation = 1.0f / 486.0f;
		planets[2].speed_orbit = 1.0f / 0.8f;
		planets[2].position = Vector3UnitX * 20.0f;
		planets[2].color = ColorFromNormalized({ 0.6f, 0.32f, 0.006f, 1.0f });

		// Earth
		planets[3].radius = 2.0f;
		planets[3].speed_rotation = 1.0f / 2.0f;
		planets[3].speed_orbit = 1.0f / 1.0f;
		planets[3].position = Vector3UnitX * 30.0f;
		planets[3].color = ColorFromNormalized({ 0.07f, 0.028f, 0.61f, 1.0f });

		// Mars
		planets[4].radius = 1.5f;
		planets[4].speed_rotation = 1.0f / 2.2f;
		planets[4].speed_orbit = 1.0f / 2.0f;
		planets[4].position = Vector3UnitX * 40.0f;
		planets[4].color = ColorFromNormalized({ 0.79f, 0.07f, 0.006f, 1.0f });

		// Jupiter
		planets[5].radius = 4.0f;
		planets[5].speed_rotation = 1.0f / 0.8f;
		planets[5].speed_orbit = 1.0f / 11.0f;
		planets[5].position = Vector3UnitX * 50.0f;
		planets[5].color = ColorFromNormalized({ 0.32f, 0.13f, 0.13f, 1.0f });

		// Saturn
		planets[6].radius = 3.0f;
		planets[6].speed_rotation = 1.0f / 1.0f;
		planets[6].speed_orbit = 1.0f / 29.4f;
		planets[6].position = Vector3UnitX * 60.0f;
		planets[6].color = ColorFromNormalized({ 0.45f, 0.45f, 0.21f, 1.0f });

		// Uranus
		planets[7].radius = 3.5f;
		planets[7].speed_rotation = 1.0f / 1.6f;
		planets[7].speed_orbit = 1.0f / 84.07f;
		planets[7].position = Vector3UnitX * 70.0f;
		planets[7].color = ColorFromNormalized({ 0.13f, 0.13f, 0.32f, 1.0f });

		// Neptune
		planets[8].radius = 4.0f;
		planets[8].speed_rotation = 1.0f / 1.8f;
		planets[8].speed_orbit = 1.0f / 164.81f;
		planets[8].position = Vector3UnitX * 80.0f;
		planets[8].color = ColorFromNormalized({ 0.21f, 0.028f, 0.79f, 1.0f });

		S3D_LoadMeshSphere(&mesh);
		S3D_CameraLookAt(&camera, { 75.0f, 60.0f, 45.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (double)renderer->height, 0.01, 1000.0);
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&mesh);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_CameraUpdate(&camera, 50.0f, 50.0f);

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		for (const Planet& planet : planets)
		{
			Matrix scale = MatrixScale(planet.radius, planet.radius, planet.radius);
			Matrix rotation = MatrixRotateY(planet.speed_rotation * GetTime());
			Matrix orbit = MatrixRotateY(planet.speed_orbit * GetTime());
			Matrix translation = MatrixTranslate(planet.position.x, planet.position.y, planet.position.z);

			Matrix world = scale * rotation * translation * orbit;
			Matrix mvp = world * view * proj;
			S3D_DrawMeshWireframes(renderer, mesh, mvp, planet.color);
		}
	}

private:
	S3D_Mesh mesh;
	S3D_Camera camera{};

	struct Planet
	{
		Vector3 position;
		Color color;

		float radius;
		float speed_rotation;
		float speed_orbit;
	};

	std::array<Planet, 9> planets;
};

// Barycentric coordinates
class Demo13 : public Demo
{
public:

	static Vector3 FS_Positions(S3D_Fragment fragment, const S3D_UniformData& uniform);
	static Vector3 FS_Normals(S3D_Fragment fragment, const S3D_UniformData& uniform);
	static Vector3 FS_Tcoords(S3D_Fragment fragment, const S3D_UniformData& uniform);
	static Vector3 FS_Barycentric(S3D_Fragment fragment, const S3D_UniformData& uniform);
	static Vector3 FS_Depth(S3D_Fragment fragment, const S3D_UniformData& uniform);

	void Load(S3D_Renderer* renderer) final
	{
		//S3D_LoadMeshSphere(&mesh);
		//S3D_LoadMeshPlane(&mesh);
		S3D_LoadMeshObj(&mesh, "./assets/meshes/head.obj");
		image = LoadImage("./assets/textures/head.png");
	}

	void Unload(S3D_Renderer* renderer) final
	{
		S3D_UnloadMesh(&mesh);
		UnloadImage(image);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_ClearDepth(renderer, 1.0f);

		static S3D_FragmentShader shaders[] = { FS_Positions, FS_Normals, FS_Tcoords, FS_Barycentric, FS_Depth };
		static int shader_index = 0;
		if (IsKeyPressed(KEY_TAB)) ++shader_index %= 5;

		Matrix world = MatrixScale(5.0f, 5.0f, 5.0f) * MatrixRotateY(GetTime() * 100.0f * DEG2RAD);
		Matrix view = MatrixLookAt(Vector3UnitZ * 10.0f, Vector3Zeros, Vector3UnitY);
		Matrix proj = MatrixPerspective(75.0f * DEG2RAD, 1.0f, 0.01f, 100.0f);
		Matrix mvp = world * view * proj;

		uniform.world = world;
		uniform.normal = MatrixTranspose(MatrixInvert(Matrix3x3(world)));
		uniform.mvp = mvp;
		uniform.image = image;

		S3D_FragmentShader fs = shaders[shader_index];
		S3D_DrawMesh(renderer, mesh, uniform, fs);
	}

private:
	Image image;
	S3D_Mesh mesh;
	S3D_UniformData uniform;
};

Vector3 Demo13::FS_Positions(S3D_Fragment f, const S3D_UniformData& uniform)
{
	return f.p;
}

Vector3 Demo13::FS_Normals(S3D_Fragment f, const S3D_UniformData& uniform)
{
	return f.n;
}

Vector3 Demo13::FS_Tcoords(S3D_Fragment f, const S3D_UniformData& uniform)
{
	return { f.t.x, f.t.y };
}

Vector3 Demo13::FS_Barycentric(S3D_Fragment f, const S3D_UniformData& uniform)
{
	return f.bc;
}

Vector3 Demo13::FS_Depth(S3D_Fragment f, const S3D_UniformData& uniform)
{
	return Vector3Ones * f.depth;
}
