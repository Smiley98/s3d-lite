
void S3D_DrawLineX(Renderer* renderer, int x, int y, int length, Color color)
{
	assert(length >= 0);

	Rectangle line_rec;
	line_rec.x = (float)x;
	line_rec.y = (float)y;
	line_rec.width = (float)length;
	line_rec.height = 1.0f;
	assert(S3D_CheckViewportContainsRec(renderer, line_rec));

	for (int i = 0; i < length; i++)
		S3D_SetPixel(renderer, x + i, y, color);
}

void S3D_DrawLineY(Renderer* renderer, int x, int y, int length, Color color)
{
	assert(length >= 0);

	Rectangle line_rec;
	line_rec.x = (float)x;
	line_rec.y = (float)y;
	line_rec.width = 1.0f;
	line_rec.height = (float)length;
	assert(S3D_CheckViewportContainsRec(renderer, line_rec));

	for (int i = 0; i < length; i++)
		S3D_SetPixel(renderer, x, y + i, color);
}

void S3D_DrawLine(Renderer* renderer, int x0, int y0, int x1, int y1, Color color)
{
	int dx = x1 - x0;
	int dy = y1 - y0;

	Rectangle line_rec;
	line_rec.x = (float)(x0 < x1 ? x0 : x1);
	line_rec.y = (float)(y0 < y1 ? y0 : y1);
	line_rec.width  = (float)(abs(dx) + 1);
	line_rec.height = (float)(abs(dy) + 1);
	assert(S3D_CheckViewportContainsRec(renderer, line_rec));

	int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	if (steps == 0)
	{
		S3D_SetPixel(renderer, x0, y0, color);
		return;
	}

	float x_step = dx / (float)steps;
	float y_step = dy / (float)steps;

	float x = (float)x0;
	float y = (float)y0;

	for (int i = 0; i <= steps; i++)
	{
		S3D_SetPixel(renderer, (int)x, (int)y, color);
		x += x_step;
		y += y_step;
	}
}
