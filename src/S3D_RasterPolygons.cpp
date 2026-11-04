
void S3D_DrawTriangleWireframes(S3D_Renderer* renderer, Vector3 ndc0, Vector3 ndc1, Vector3 ndc2, Color color)
{
	Vector2i screen0 = S3D_NDCToScreen(renderer, { ndc0.x, ndc0.y});
	Vector2i screen1 = S3D_NDCToScreen(renderer, { ndc1.x, ndc1.y});
	Vector2i screen2 = S3D_NDCToScreen(renderer, { ndc2.x, ndc2.y});
	//Vector2 screen0 = S3D_NDCToScreen2(renderer, ndc0);
	//Vector2 screen1 = S3D_NDCToScreen2(renderer, ndc1);
	//Vector2 screen2 = S3D_NDCToScreen2(renderer, ndc2);

	S3D_DrawLine(renderer, screen0.x, screen0.y, screen1.x, screen1.y, color);
	S3D_DrawLine(renderer, screen1.x, screen1.y, screen2.x, screen2.y, color);
	S3D_DrawLine(renderer, screen2.x, screen2.y, screen0.x, screen0.y, color);
}
