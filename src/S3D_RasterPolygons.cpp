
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
