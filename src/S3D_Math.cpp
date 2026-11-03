
inline Vector2 S3D_NDCToScreen(S3D_Renderer* renderer, Vector2 ndc)
{
	Vector2 screen;
	screen.x = (ndc.x + 1.0f) * 0.5f * ((float)renderer->width  - 1.0f);
	screen.y = (ndc.y + 1.0f) * 0.5f * ((float)renderer->height - 1.0f);
	return screen;
}

inline Vector2 S3D_ScreenToNDC(S3D_Renderer* renderer, Vector2 screen)
{
	Vector2 ndc;
	ndc.x = (screen.x / (((float)renderer->width  - 1.0f) * 0.5f)) - 1.0f;
	ndc.y = (screen.y / (((float)renderer->height - 1.0f) * 0.5f)) - 1.0f;
	return ndc;
}

inline Vector2 S3D_ClampToScreen(S3D_Renderer* renderer, Vector2 position)
{
	position = Vector2Clamp(position, Vector2Zeros, { renderer->width - 1.0f, renderer->height - 1.0f });
	return position;
}

inline Vector2 S3D_GetMousePosition(S3D_Renderer* renderer)
{
	Vector2 mouse = S3D_ClampToScreen(renderer, GetMousePosition());
	mouse.y = (renderer->height - 1.0f) - mouse.y;
	return mouse;
}

inline bool S3D_CheckScreenContainsRec(S3D_Renderer* renderer, S3D_Rectangle rec)
{
	bool result =
		rec.min.x >= 0 &&
		rec.min.y >= 0 &&
		rec.max.x < renderer->width &&
		rec.max.y < renderer->height;
	return result;
}

inline bool S3D_CheckScreenContainsCircle(S3D_Renderer* renderer, int cx, int cy, int cr)
{
	S3D_Rectangle rec;
	rec.min = { cx - cr, cy - cr };
	rec.max = { cx + cr, cy + cr };

	bool result = S3D_CheckScreenContainsRec(renderer, rec);
	return result;
}
