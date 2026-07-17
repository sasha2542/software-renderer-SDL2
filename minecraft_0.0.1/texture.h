#ifndef TEXTURE_H
#define TEXTURE_H
#include "sdl_include.h"
#include <xmmintrin.h>
#include<iostream>
#include <math.h>

namespace GL {

	struct Texture {

		unsigned* pixels;

		int width, height;

		int log2_width, log2_height;


	};

	Texture* textureLoad(const char* path);

	void textureFree(Texture* texture);

}


#endif