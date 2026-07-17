#include "graphic.h"


namespace GL {

	void init() {

		GL_MATH::init();
		GL::allocInit();

	}

	void free() {

		GL::allocFree();
		GL_MATH::mathDestroy();

	}

}