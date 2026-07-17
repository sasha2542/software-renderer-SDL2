#include "screen.h"
#include "frameMemoryAllocator.h"

namespace GL {

	Screen* screenCreate(int width, int height, const char* name) {

		Screen* screen = (Screen*) _mm_malloc(sizeof(Screen), 64);
		(*screen).window = SDL_CreateWindow(name, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
		//SDL_SetVideo


		//std::cout << SDL_GetPixelFormatName((*SDL_GetWindowSurface((*screen).window)).format -> format);



		(*screen).width = width;
		(*screen).height = height;
		(*screen).pixels = (unsigned*)(*SDL_GetWindowSurface((*screen).window)).pixels;
		(*screen).zBuffer = (float*)_mm_malloc(sizeof(float) * width * height, 64);
		(*screen).remainderDiv4ClearLenght = ((*screen).width * (*screen).height) % 4;
		(*screen).div4ClearLenght = (*screen).width * (*screen).height / 4;
		(*screen).height -= 2;

		(*screen).zBufferClearValue = 99999.f;


		return screen;

	}

	void screenDestroy(Screen* screen) {

		_mm_free((*screen).zBuffer);
		SDL_DestroyWindow((*screen).window);
		_mm_free(screen);

	}

	void screenRender(Screen* screen) {

		SDL_UpdateWindowSurface((*screen).window);

	}

	void screenClear(Screen* screen) {

		int d4cl = (*screen).div4ClearLenght,
			rd4cl = (*screen).remainderDiv4ClearLenght;
		float
			* begin = (float*)(*screen).pixels,
			*zBufferBegin = (*screen).zBuffer;

		static const __m128 zero128 = _mm_setzero_ps();
		__m128 zBufferClearValue128 = _mm_load1_ps(&(*screen).zBufferClearValue);

		for (int i = 0; i < d4cl; i++) {

			//_mm_stream_ps(begin, zero128); 
			//begin += 4;

			_mm_stream_ps(zBufferBegin, zBufferClearValue128);
			zBufferBegin += 4;

		}

		for (int i = 0; i < rd4cl; i++) {

			(*begin) = 0;
			++begin;

			(*zBufferBegin) = (*screen).zBufferClearValue;
			++zBufferBegin;

		}

		allocClear();

	}

}