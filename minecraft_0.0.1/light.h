#ifndef LIGHT_H
#define LIGHT_H
#include <xmmintrin.h>

namespace GL {

	struct Light {

		float* coords;


	};

	Light* lightCreate(float x, float y, float z, float w);

	void lightDestroy(Light* light);

}

#endif
