#ifndef STRUCT_TRIANGLE_H
#define STRUCT_TRIANGLE_H
#include <xmmintrin.h>
#include "frameMemoryAllocator.h"
#include <iostream>

namespace GL {

	union vData {

		float data4f[4];
		__m128 data128;

	};

	struct Triangle {

		//бшпнбмеммши он 16 аюирюл люяяхбш дкъ йннпдхмюр х дкъ юррпхаср бепьхм

		vData
			* v0 = (vData*)GL::alloc(sizeof(vData) * 6),
			* v1 = v0 + 1,
			* v2 = v0 + 2,
			* attr_0 = v0 + 3,
			* attr_1 = v0 + 4,
			* attr_2 = v0 + 5;

	};

	//Triangle* triangleCreate();

}


#endif