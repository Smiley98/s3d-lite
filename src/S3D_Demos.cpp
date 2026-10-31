struct Renderer
{
	Rectangle viewport;
	Image screen_image;
	Texture screen_texture;
};

class Demo
{
public:
	virtual void Load(Renderer& renderer) {}
	virtual void Unload(Renderer& renderer) {}

	virtual void Update(Renderer& renderer) {}
	virtual void Draw(Renderer& renderer) {}
};

// Demo 1: screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(Renderer& renderer) final
	{
		// Get students to note the difference between RG-gradient in Shadertoy vs S3D
		// (Windows screen-space vs OpenGL screen-space, ask them how to fix it [answer: flip image vertically])!
		Image& image = renderer.screen_image;
		for (int y = 0; y < image.height; y++)
		{
			for (int x = 0; x < image.width; x++)
			{
				float u = x / (float)image.width;
				float v = y / (float)image.height;
				Color color = ColorFromNormalized({ u, v, 0.0f, 1.0f });

				S3D_SetPixel(&image, x, y, color);
			}
		}
	}
};

class Demo2 : public Demo
{
public:

};

class Demo3 : public Demo
{
public:

};

class Demo4 : public Demo
{
public:

};

class Demo5 : public Demo
{
public:

};
