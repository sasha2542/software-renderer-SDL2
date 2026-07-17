#include "frameMemoryAllocator.h"

namespace GL {

	StructFrameAllocator frameAllocator;

	void allocInit(int size) {

		frameAllocator.size = size;
		frameAllocator.begin = (char*)_mm_malloc(size, 8 * 1024);
		frameAllocator.offset = 0;

	}

	void allocFree() {

		_mm_free(frameAllocator.begin);
		frameAllocator.size = 0;
		frameAllocator.offset = 0;

	}

	char* alloc(int size) {

		size = (size + 15) & ~15;

		if (frameAllocator.offset + size > frameAllocator.size) {

			frameAllocator.size = frameAllocator.size << 1;

			char* begin = (char*) _mm_malloc(frameAllocator.size, 64);

			memcpy(begin, frameAllocator.begin, frameAllocator.offset);

			_mm_free(frameAllocator.begin);

			frameAllocator.begin = begin;


		}

		char* p = frameAllocator.begin + frameAllocator.offset;

		frameAllocator.offset += size;

		return p;

	}

	int allocSize() {

		return frameAllocator.size;

	}

	void allocClear() {

		frameAllocator.offset = 0;

	}


}