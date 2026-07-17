#ifndef RENDER_TRIANGLE
#define RENDER_TRIANGLE
#include <xmmintrin.h>
#include "Screen.h"
#include "struct_triangle.h"
#include "texture.h"

namespace GL {

	void drawHLine(Screen* screen, int x0, int x1, int y0, unsigned color);

	void renderTriangle(Screen* screen, Triangle* tmpTriangle, Texture* texture);

}


#endif