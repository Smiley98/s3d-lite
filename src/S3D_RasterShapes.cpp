

void S3D_DrawRectangle(Renderer* renderer, Rectangle rec, Color color)
{
	assert(S3D_CheckViewportContainsRec(renderer, rec));
	for (int y = (int)rec.y; y < (int)(rec.y + rec.height); y++)
	{
		for (int x = (int)rec.x; x < (int)(rec.x + rec.width); x++)
		{
			S3D_SetPixel(renderer, x, y, color);
		}
	}
}

void S3D_DrawRectangleLines(Renderer* renderer, Rectangle rec, Color color)
{
	assert(S3D_CheckViewportContainsRec(renderer, rec));
	int x = (int)rec.x;
	int y = (int)rec.y;
	int w = (int)rec.width;
	int h = (int)rec.height;

	S3D_DrawLineX(renderer, x, y, w, color);
	S3D_DrawLineY(renderer, x, y, h, color);
	S3D_DrawLineX(renderer, x, y + h - 1, w, color);
	S3D_DrawLineY(renderer, x + w - 1, y, h, color);
}

void S3D_DrawCircle(Renderer* renderer, Vector2 center, float radius, Color color)
{
	assert(S3D_CheckViewportContainsCircle(renderer, center, radius));
	int cx = (int)center.x;
	int cy = (int)center.y;
	int cr = (int)radius;

	int x = 0;
	int y = cr;
	int d = 3 - 2 * cr;

	auto line = [&](int lx, int ly, int l)
	{
		for (int dx = -l; dx <= l; dx++)
			S3D_SetPixel(renderer, lx + dx, ly, color);
	};

	while (y >= x)
	{
		line(cx, cy + y, x);
		line(cx, cy - y, x);
		line(cx, cy + x, y);
		line(cx, cy - x, y);

		x++;
		if (d > 0)
		{
			y--;
			d = d + 4 * (x - y) + 10;
		}
		else
		{
			d = d + 4 * x + 6;
		}
	}
}

void S3D_DrawCircleLines(Renderer* renderer, Vector2 center, float radius, Color color)
{
	assert(S3D_CheckViewportContainsCircle(renderer, center, radius));
	int cx = (int)center.x;
	int cy = (int)center.y;
	int cr = (int)radius;

	int x = 0;
	int y = cr;
	int d = 3 - 2 * cr;

	while (y >= x)
	{
		S3D_SetPixel(renderer, cx + x, cy + y, color);
		S3D_SetPixel(renderer, cx - x, cy + y, color);
		S3D_SetPixel(renderer, cx + x, cy - y, color);
		S3D_SetPixel(renderer, cx - x, cy - y, color);
		S3D_SetPixel(renderer, cx + y, cy + x, color);
		S3D_SetPixel(renderer, cx - y, cy + x, color);
		S3D_SetPixel(renderer, cx + y, cy - x, color);
		S3D_SetPixel(renderer, cx - y, cy - x, color);

		x++;
		if (d > 0)
		{
			y--;
			d = d + 4 * (x - y) + 10;
		}
		else
		{
			d = d + 4 * x + 6;
		}
	}
}
