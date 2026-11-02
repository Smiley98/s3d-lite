
inline void S3D_DrawLineX(Renderer* renderer, int row, int x0, int x1, Color color)
{
	Rectangle line_rec;
	line_rec.x = fminf(x0, x1);
	line_rec.y = row;
	line_rec.width = fabs(x1 - x0);
	line_rec.height = 1.0f;
	assert(S3D_CheckViewportContainsRec(renderer, line_rec));

	for (int x = x0; x <= x1; x++)
		S3D_SetPixel(renderer, x, row, color);
}

inline void S3D_DrawLineY(Renderer* renderer, int col, int y0, int y1, Color color)
{
	Rectangle line_rec;
	line_rec.x = col;
	line_rec.y = fminf(y0, y1);
	line_rec.width = 1.0f;
	line_rec.height = fabs(y1 - y0);
	assert(S3D_CheckViewportContainsRec(renderer, line_rec));

	for (int y = y0; y <= y1; y++)
		S3D_SetPixel(renderer, col, y, color);
}

inline void S3D_DrawLine(Renderer* renderer, int x0, int y0, int x1, int y1, Color color, bool safe = false)
{
	int dx = x1 - x0;
	int dy = y1 - y0;

	int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	float x_step = dx / (float)steps;
	float y_step = dy / (float)steps;

	float x = x0;
	float y = y0;

	Rectangle line_rec;
	line_rec.x = fminf(x0, x1);
	line_rec.y = fminf(y0, y1);
	line_rec.width = fabsf(x1 - x0);
	line_rec.height = fabsf(y1 - y0);
	assert(S3D_CheckViewportContainsRec(renderer, line_rec));

	for (int i = 0; i <= steps; i++)
	{
		S3D_SetPixel(renderer, x, y, color);
		x += x_step;
		y += y_step;
	}
}
