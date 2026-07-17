#include "texture.h"

namespace GL {

	inline void showB(unsigned v) {

		std::cout << std::endl << " { ";

		for (int j = 0; j < 8; j++) {

			std::cout << (v & 1);

			v = v >> 1;;

		}

		std::cout << "__";

		for (int j = 0; j < 8; j++) {

			std::cout << (v & 1);

			v = v >> 1;;

		}

		std::cout << "__";

		for (int j = 0; j < 8; j++) {

			std::cout << (v & 1);

			v = v >> 1;;

		}

		std::cout << "__";

		for (int j = 0; j < 8; j++) {

			std::cout << (v & 1);

			v = v >> 1;;

		}


		std::cout << " } ";

	}

	// формат окна RGB, поэтому преобразовывать BMP нужно к rgb формату 

	Texture* textureLoad(const char* path) {

		SDL_Surface* surface = SDL_LoadBMP(path);

		Texture* texture = (Texture*) _mm_malloc(sizeof(Texture), 64);

		int
			width = (*surface).w,
			height = (*surface).h;

		(*texture).width = width;
		(*texture).height = height;

		(*texture).log2_height = std::log2f(height);
		(*texture).log2_width = std::log2f(width);

		unsigned* pixels = (unsigned*) (*surface).pixels;

		unsigned* newPixels = (unsigned*) _mm_malloc(sizeof(unsigned) * width * (height + 2), 64);
		(*texture).pixels = newPixels;

		int size4 = (width * height) >> 2 ;
		int size = (width * height) % 4;

		for (int i = 0; i < size4; i ++) {

			_mm_store_si128((__m128i*)newPixels + i, _mm_load_si128(((__m128i*) pixels + i)));

		}

		size4 << 2;

		for (int i = 0; i < size; i++) {

			newPixels[size4 + i] = pixels[size4 + i];

		}

		SDL_FreeSurface(surface);
		
		return texture;

	}

	void textureFree(Texture* texture) {

		_mm_free((*texture).pixels);
		_mm_free(texture);

	}


}