#include "light.h"


namespace GL {

	Light* lightCreate(float x, float y, float z, float w) {

		Light* light = new Light;

		(*light).coords = (float*)_mm_malloc(sizeof(float) * 4, 16);
		_mm_store_ps((*light).coords, _mm_set_ps(w, z, y, x));

		return light;

	}

	void lightDestroy(Light* light) {

		_mm_free((*light).coords);

	}

}