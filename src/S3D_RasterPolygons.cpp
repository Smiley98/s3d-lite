
void S3D_DrawTriangleWireframes(S3D_Renderer* renderer, Vector3 ndc0, Vector3 ndc1, Vector3 ndc2, Color color0, Color color1 = BLANK, Color color2 = BLANK)
{
	Vector2i screen0 = S3D_NDCToScreen(renderer, ndc0);
	Vector2i screen1 = S3D_NDCToScreen(renderer, ndc1);
	Vector2i screen2 = S3D_NDCToScreen(renderer, ndc2);

	color1 = ColorIsEqual(color1, BLANK) ? color0 : color1;
	color2 = ColorIsEqual(color2, BLANK) ? color0 : color2;

	S3D_DrawLine(renderer, screen0.x, screen0.y, screen1.x, screen1.y, color0, color1);
	S3D_DrawLine(renderer, screen1.x, screen1.y, screen2.x, screen2.y, color1, color2);
	S3D_DrawLine(renderer, screen2.x, screen2.y, screen0.x, screen0.y, color2, color0);
}

void S3D_DrawMeshWireframes(S3D_Renderer* renderer, const S3D_Mesh& mesh, Matrix mvp, Color color)
{
	for (size_t i = 0; i < mesh.indices.size(); i += 3)
	{
		Vector3 p0 = MatrixPerspectiveDivide(mesh.positions[mesh.indices[i + 0]], mvp);
		Vector3 p1 = MatrixPerspectiveDivide(mesh.positions[mesh.indices[i + 1]], mvp);
		Vector3 p2 = MatrixPerspectiveDivide(mesh.positions[mesh.indices[i + 2]], mvp);
		S3D_DrawTriangleWireframes(renderer, p0, p1, p2, color);
	}
}

void S3D_DrawMeshWireframesColor(S3D_Renderer* renderer, const S3D_Mesh& mesh, Matrix mvp, const std::vector<Color>& colors)
{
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

void S3D_DrawMesh(S3D_Renderer* renderer, const S3D_Mesh& mesh, S3D_UniformData uniform)
{	
	std::vector<S3D_Vertex> vertices;
	vertices.resize(mesh.indices.size());
	for (size_t i = 0; i < mesh.indices.size(); i++)
	{
		Vector3 position_local = mesh.positions[mesh.indices[i]];
		Vector3 normal_local = mesh.normals[mesh.indices[i]];
		Vector2 tcoord_local = mesh.tcoords[mesh.indices[i]];

		S3D_Vertex& vertex = vertices[i];
		vertex.position = position_local * uniform.mat_world;
		vertex.normal = Vector3Normalize(normal_local * uniform.mat_normal);
		vertex.tcoord = { tcoord_local.x, 1.0f - tcoord_local.y };
		// OpenGL uses [0, 0] as bottom-left but image memory has [0, 0] as top-left

		vertex.ndc = MatrixPerspectiveDivide(position_local, uniform.mat_mvp);
		vertex.screen = S3D_NDCToScreen(renderer, vertex.ndc);
	}

	std::vector<S3D_Rectangle> aabbs;
	aabbs.resize(vertices.size() / 3);

	for (size_t i = 0; i < aabbs.size(); i++)
	{
		const Vector2i min = { 0, 0 };
		const Vector2i max = { renderer->width - 1, renderer->height - 1 };

		S3D_Rectangle& aabb = aabbs[i];
		aabb.min = max;
		aabb.max = min;

		for (size_t j = 0; j < 3; j++)
		{
			const S3D_Vertex& vertex = vertices[i * 3 + j];
			aabb.min = Vector2iMin(aabb.min, vertex.screen);
			aabb.max = Vector2iMax(aabb.max, vertex.screen);
		}

		aabb.min = Vector2iMax(aabb.min, min);
		aabb.max = Vector2iMin(aabb.max, max);
	}

	// Face-culling
	for (size_t i = 0; i < vertices.size(); i += 3)
	{
		const S3D_Vertex& v0 = vertices[i + 0];
		const S3D_Vertex& v1 = vertices[i + 1];
		const S3D_Vertex& v2 = vertices[i + 2];
	
		Vector2 v01 = { v1.screen.x - v0.screen.x, v1.screen.y - v0.screen.y };
		Vector2 v02 = { v2.screen.x - v0.screen.x, v2.screen.y - v0.screen.y };
		float area = Vector2CrossProduct(v01, v02);
		if (area <= EPSILON)
		{
			S3D_Rectangle& aabb = aabbs[i / 3];
			aabb.min = { 1, 1 };
			aabb.max = { 0, 0 };
		}
	}

	for (size_t i = 0; i < vertices.size(); i += 3)
	{
		const S3D_Vertex& v0 = vertices[i + 0];
		const S3D_Vertex& v1 = vertices[i + 1];
		const S3D_Vertex& v2 = vertices[i + 2];
		const S3D_Rectangle& aabb = aabbs[i / 3];

		for (int x = aabb.min.x; x <= aabb.max.x; x++)
		{
			for (int y = aabb.min.y; y <= aabb.max.y; y++)
			{
				Vector3 bc = Vector3Zeros;
				{
					Vector3 p = { x, y, 0.0f };
					Vector3 a = { v0.screen.x, v0.screen.y, 0.0f };
					Vector3 b = { v1.screen.x, v1.screen.y, 0.0f };
					Vector3 c = { v2.screen.x, v2.screen.y, 0.0f };
					bc = Vector3Barycenter(p, a, b, c);

					bool low = bc.x < 0.0f || bc.y < 0.0f || bc.z < 0.0f;
					bool high = bc.x > 1.0f || bc.y > 1.0f || bc.z > 1.0f;
					if (low || high) continue;
				}

				float depth = v0.ndc.z * bc.x + v1.ndc.z * bc.y + v2.ndc.z * bc.z;
				if (depth > S3D_GetPixelDepth(renderer->depth_buffer, x, y))
					continue;
				else
					S3D_SetPixelDepth(renderer->depth_buffer, x, y, depth);

				Vector3 p = v0.position * bc.x + v1.position * bc.y + v2.position * bc.z;
				Vector3 n = v0.normal * bc.x + v1.normal * bc.y + v2.normal * bc.z;
				Vector2 t = v0.tcoord * bc.x + v1.tcoord * bc.y + v2.tcoord * bc.z;

				//Color color = ColorFromNormalized({ bc.x, bc.y, bc.z, 1.0f });
				 
				//Color color = ColorFromNormalized({ t.x, t.y, 0.0f, 1.0f });

				//p = Vector3Clamp(p, Vector3Zeros, Vector3Ones);
				//Color color = ColorFromNormalized({ p.x, p.y, p.z, 1.0f });

				//n = Vector3Clamp(n, Vector3Zeros, Vector3Ones);
				//Color color = ColorFromNormalized({ n.x, n.y, n.z, 1.0f });

				Color color = S3D_SampleImage(uniform.image, t.x, t.y);
				//Color color = ColorFromNormalized({ depth, depth, depth, 1.0f });
				// TODO -- make linear depth shader?

				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
}
