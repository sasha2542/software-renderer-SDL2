#ifndef SCREEN_H
#define SCREEN_H
#include "sdl_include.h"
#include <iostream>



namespace GL {

	struct Screen {

		SDL_Window* window;
		unsigned* pixels;
		int
			width,
			height,
			div4ClearLenght,
			remainderDiv4ClearLenght;
		float* zBuffer;
		float zBufferClearValue;

	};

	Screen* screenCreate(int width, int height, const char* name);
	void screenDestroy(Screen* screen);
	void screenRender(Screen* screen);
	void screenClear(Screen* screen);

}

#endif