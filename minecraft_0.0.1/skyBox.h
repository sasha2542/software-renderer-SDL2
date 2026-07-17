#ifndef SKYBOX_H
#define SKYBOX_H
#define _CRT_SECURE_NO_WARNINGS
#include "texture.h"
#include <xmmintrin.h>
#include "sdl_include.h"
#include "tools.h"


namespace GL {

	struct SkyBox {

		__m128 
			*vertices,
			*pVertices;
		int countVertices;
		int countUv;
		int countTriangles;
		Texture* texture;
		float* uv;
		int* indices;

	};

	SkyBox* skyBoxLoad(const char* path);
	void skyBoxDestroy(SkyBox* sky);
	void skyBoxRender(SkyBox* sky);

	

}

 

#endif