#include <raylib.h>
#include <rlgl.h>
#include <raymath.h>
#include <raygui.h>

#include <vector>
#include <cassert>

struct Renderer
{
	Rectangle viewport;
	Image color_buffer;
	//Image depth_buffer;
};

#include "S3D_Math.cpp"
#include "S3D_Raster.cpp"
#include "S3D_RasterLines.cpp"
#include "S3D_RasterShapes.cpp"
#include "S3D_RasterPolygons.cpp"

#include "S3D_Demos.cpp"
