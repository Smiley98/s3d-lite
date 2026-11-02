
inline Vector2 S3D_NDCToScreen(Vector2 ndc, Rectangle viewport)
{
	Vector2 screen;
	screen.x = (ndc.x + 1.0f) * 0.5f * (viewport.width  - 1.0f) + viewport.x;
	screen.y = (ndc.y + 1.0f) * 0.5f * (viewport.height - 1.0f) + viewport.y;
	return screen;
}

inline Vector2 S3D_ScreenToNDC(Vector2 screen, Rectangle viewport)
{
	Vector2 ndc;
	ndc.x = (screen.x - viewport.x) / ((viewport.width  - 1.0f) * 0.5f) - 1.0f;
	ndc.y = (screen.y - viewport.y) / ((viewport.height - 1.0f) * 0.5f) - 1.0f;
	return ndc;
}

inline float S3D_ViewportMaxX(Rectangle viewport)
{
	return viewport.x + viewport.width - 1.0f;
}

inline float S3D_ViewportMaxY(Rectangle viewport)
{
	return viewport.y + viewport.height - 1.0f;
}

inline Vector2 S3D_ClampToViewport(Vector2 screen, Rectangle viewport)
{
	screen = Vector2Clamp(
		screen,
		{ viewport.x, viewport.y },
		{ S3D_ViewportMaxX(viewport), S3D_ViewportMaxY(viewport) });
	return screen;
}

inline Vector2 S3D_GetMousePosition(Rectangle viewport)
{
	Vector2 mouse = S3D_ClampToViewport(GetMousePosition(), viewport);
	mouse.y = S3D_ViewportMaxY(viewport) - (mouse.y - viewport.y);
	return mouse;
}

inline bool S3D_CheckViewportContainsRec(Renderer* renderer, Rectangle rec)
{
	Rectangle vp = renderer->viewport;
	bool result =
		rec.x >= vp.x &&
		rec.x + rec.width  <= vp.x + vp.width &&
		rec.y >= vp.y &&
		rec.y + rec.height <= vp.y + vp.height;
	return result;
}

inline bool S3D_CheckViewportContainsCircle(Renderer* renderer, Vector2 center, float radius)
{
	Rectangle vp = renderer->viewport;
	bool result =
		center.x - radius >= vp.x &&
		center.x + radius <= S3D_ViewportMaxX(vp) &&
		center.y - radius >= vp.y &&
		center.y + radius <= S3D_ViewportMaxY(vp);
	return result;
}
