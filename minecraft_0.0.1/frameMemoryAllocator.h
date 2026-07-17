#ifndef FRAMEMEMORYALLOCATOR_H
#define FRAMEMEMORYALLOCATOR_H
#include <xmmintrin.h>
#include <memory.h>

namespace GL {

	struct StructFrameAllocator {

		int offset = 0, size = 0;

		char* begin;// = (char*)_mm_malloc(64, 64);

	};

	extern StructFrameAllocator frameAllocator;

	void allocInit(int size = 16 * 1024);

	void allocFree();

	char* alloc(int size);

	int allocSize();

	void allocClear();

}

#endif