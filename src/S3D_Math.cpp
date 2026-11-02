
inline Vector2 S3D_NDCToScreen(Vector2 ndc, Rectangle viewport)
{
	Vector2 screen;
	screen.x = (ndc.x + 1.0f) * (viewport.width / 2.0f) + viewport.x;
	screen.y = (ndc.y + 1.0f) * (viewport.height / 2.0f) + viewport.y;
	return screen;
}

inline Vector2 S3D_ScreenToNDC(Vector2 screen, Rectangle viewport)
{
	Vector2 ndc;
	ndc.x = (screen.x - viewport.x) / (viewport.width / 2.0f) - 1.0f;
	ndc.y = (screen.y - viewport.y) / (viewport.height / 2.0f) - 1.0f;
	return ndc;
}

inline Vector2 S3D_ClampToViewport(Vector2 screen, Rectangle viewport)
{
	screen = Vector2Clamp(screen, { viewport.x, viewport.y }, { viewport.width, viewport.height });
	return screen;
}

inline Vector2 S3D_GetMousePosition(Rectangle viewport)
{
	Vector2 mouse = S3D_ClampToViewport(GetMousePosition(), viewport);
	mouse.y = viewport.height - mouse.y;
	return mouse;
}

inline bool S3D_CheckViewportContainsRec(Renderer* renderer, Rectangle rec)
{
	Rectangle vp = renderer->viewport;
	bool result =
		rec.x >= vp.x &&
		rec.x + rec.width <= vp.x + vp.width &&
		rec.y >= vp.y &&
		rec.y + rec.height <= vp.y + vp.height;
	return result;
}

inline bool S3D_CheckViewportContainsCircle(Renderer* renderer, Vector2 center, float radius)
{
	Rectangle vp = renderer->viewport;
	bool result =
		center.x - radius >= vp.x &&
		center.x + radius <= vp.x + vp.width &&
		center.y - radius >= vp.y &&
		center.y + radius <= vp.y + vp.height;
	return result;
}
