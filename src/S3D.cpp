#include <raylib.h>
#include <rlgl.h>
#include <raymath.h>
#include <raygui.h>

#include <vector>
#include <cassert>

struct Vector2i
{
	int x;
	int y;
};

struct S3D_Rectangle
{
	Vector2i min;
	Vector2i max;
};

struct S3D_Renderer
{
	int width;
	int height;
	Image color_buffer;
	//Image depth_buffer;
};

#include "S3D_Math.cpp"
#include "S3D_Raster.cpp"
#include "S3D_RasterLines.cpp"
#include "S3D_RasterShapes.cpp"
#include "S3D_RasterPolygons.cpp"

#include "S3D_Demos.cpp"
