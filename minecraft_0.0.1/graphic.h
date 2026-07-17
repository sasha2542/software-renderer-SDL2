#define _CRT_SECURE_NO_WARNINGS
#ifndef GRAPHIC_H
#define GRAPHIC_H

#include <xmmintrin.h>
#include "sdl_include.h"
#include "frameMemoryAllocator.h"
#include "tools.h"
#include "gl_math_.h"
#include "screen.h"
#include "struct_triangle.h"
#include "render_triangle.h"
#include "obj_model.h"
#include "light.h"
#include "camera.h"
#include "scene.h"

namespace GL {

	void init();

	void free();

}


#endif

