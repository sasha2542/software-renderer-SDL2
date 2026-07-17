#ifndef GRAPHIC_H
#define GRAPHIC_H
#include "sdl2/include/SDL.h"
#pragma comment(lib, "sdl2/lib/x64/SDL2.lib")
#pragma comment(lib, "sdl2/lib/x64/SDL2main.lib")
#pragma comment(lib, "sdl2/lib/x64/SDL2test.lib")
#include <xmmintrin.h>

extern "C" {

	struct Screen {

		SDL_Window* window;
		unsigned* pixels;
		int width, height;
		float* zBuffer;

	};


	Screen* createScreen(int width, int height, const char* name);
	void destroyScreen(Screen* screen);
	//void clearScreen(Screen* screen);
	void renderScreen(Screen* screen);




	Screen* createScreen(int width,int height, const char* name ) {

		Screen* screen = new Screen;
		(*screen).window = SDL_CreateWindow(name, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
		(*screen).width = width;
		(*screen).height = height;
		(*screen).pixels = (unsigned*) (*SDL_GetWindowSurface((*screen).window)).pixels;
		(*screen).zBuffer = (float*) _mm_malloc(sizeof(float) * width * height, 16);
		(*screen).height -= 2;
		return screen;

	}

	void destroyScreen(Screen* screen) {

		_mm_free((*screen).zBuffer);
		SDL_DestroyWindow((*screen).window);

	}

	void renderScreen(Screen* screen) {

		SDL_UpdateWindowSurface((*screen).window);

	}

	void drawHLine(Screen* screen, int x0, int x1, int y0, unsigned color) {

		__m128 color128 = _mm_set_ps(color, color, color, color);
		unsigned* pixels = (*screen).pixels;
		pixels = pixels + (*screen).width * y0;

		if (x0 < x1) {

			int div4 = (x1 - x0) >> 2; pixels += x0;

			if (div4) {

				__m128 color128 = _mm_set_ps(color, color, color, color);

				while (div4--) {

					_mm_store_ps((float*)pixels + x0, color128);
					x0 += 4;

				}

			}

			while (x0 < x1) {

				pixels[x0] = color; ++x0;

			}
			 

			return;

		}

		int div4 = (x0 - x1) >> 2; pixels += x1;

		if (div4) {

			__m128 color128 = _mm_set_ps(color, color, color, color);

			while (div4--) {

				_mm_store_ps((float*)pixels + x1, color128);
				x1 += 4;

			}

		}

		while (x1 < x0) {

			pixels[x1] = color; ++x1;

		}


		return;

	}

	
	void inline _fillTriangle(Screen* screen, float* vertices, unsigned color) {

		__m128 buff0, buff1;// float* buff0_f = (float*)&buff0;

		// y0 > y2 - swap
		if (vertices[1] > vertices[9]) {

			buff0 = _mm_load_ps(vertices);
			_mm_store_ps(vertices, _mm_load_ps(vertices + 8));
			_mm_store_ps(vertices + 8, buff0);

		}

		// y0 > y1 - swap

		if (vertices[1] > vertices[5]) {

			buff0 = _mm_load_ps(vertices);
			_mm_store_ps(vertices, _mm_load_ps(vertices + 4));
			_mm_store_ps(vertices + 4, buff0);

		}

		// y1 > y2 - swap

		if (vertices[5] > vertices[9]) {

			buff0 = _mm_load_ps(vertices + 4);
			_mm_store_ps(vertices + 4, _mm_load_ps(vertices + 8));
			_mm_store_ps(vertices + 8, buff0);

		}

		//std::cout <<
			//"triangle: " << std::endl << " v0: " << vertices[0] << " ; " << vertices[1] << " ; " << vertices[2] << " ; " << vertices[3] << std::endl <<
			//"triangle: " << std::endl << " v1: " << vertices[4] << " ; " << vertices[5] << " ; " << vertices[6] << " ; " << vertices[7] << std::endl <<
			//"triangle: " << std::endl << " v2: " << vertices[8] << " ; " << vertices[9] << " ; " << vertices[10] << " ; " << vertices[11] << std::endl << "-----------------------------------" << std::endl;

		// перевод в экранные координаты. формула :  (v + 1)(wind_size - 1)/2

		
		vertices[0] = (vertices[0] + 1) * ((*screen).width - 1) / 2;
		vertices[1] = (vertices[1] + 1) * ((*screen).height - 1) / 2;
		vertices[4] = (vertices[4] + 1) * ((*screen).width - 1) / 2;
		vertices[5] = (vertices[5] + 1) * ((*screen).height - 1) / 2;

		vertices[8] = (vertices[8] + 1) * ((*screen).width - 1) / 2;
		vertices[9] = (vertices[9] + 1) * (((*screen).height - 1) >> 2);

		//				v0
		//				/|
		//	   dy0 ->  / |	
		//			v1/  |
		//			  \  |	<- dy2
		//	   dy1 ->  \ |
		//				\|
		//				v2

		float   dy0 = vertices[5] - vertices[1],
			dy1 = vertices[9] - vertices[5],
			dy2 = vertices[9] - vertices[1],

			dx0 = (vertices[4] - vertices[0]) / dy0,
			dx1 = (vertices[8] - vertices[4]) / dy1,
			dx2 = (vertices[8] - vertices[0]) / dy2,

			x0 = vertices[0], x1 = vertices[0];

		 
		while (vertices[1] < vertices[5]) {

			drawHLine(screen, x0, x1, vertices[1], color);

			++vertices[1]; x0 += dx0; x1 += dx2;

		}

		x1 = vertices[4];

		while (vertices[1] <= vertices[9]) {

			drawHLine(screen, x0, x1, vertices[1] , color);

			++vertices[1]; x0 += dx1; x1 += dx2;


		}

	}


	void clipTriangle(Screen* screen, float* vertices, unsigned color) {

		__m128 set_1 = _mm_set_ps(0, 1, 1,1),
		set_1_inv = _mm_set_ps(0, -1, -1, -1),
		bool_res,
		k128,
		vector128_buff;
		float* bool_res_arr = (float*)&bool_res;
		float k;

		//x axis / > 1 ____####################################

		bool_res = _mm_cmpgt_ps(_mm_set_ps(0, vertices[8], vertices[4], vertices[0]), set_1);
		
		if (bool_res_arr[0]) {

			if (bool_res_arr[1]) {

				if (bool_res_arr[2]) {

					return;

				}

				// vertex 0 - 2

				k = (vertices[8] - 1) / (vertices[8] - vertices[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices, _mm_sub_ps(	vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)	));

				// vertex 1 - 2

				k = (vertices[8] - 1) / (vertices[8] - vertices[4]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				goto x_axis_less;

			}

			if (bool_res_arr[2]) {

				if (bool_res_arr[1]) {

					return;

				}

				// 0 - 1

				k = (vertices[4] - 1) / (vertices[4] - vertices[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// 2 - 1

				k = (vertices[4] - 1) / (vertices[4] - vertices[8]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto x_axis_less;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 0 - 1 triangle

				k = (vertices[4] - 1) / (vertices[4] - vertices[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices));

				// vertex 0 - 2 new trianle

				k = (new_triangle[8] - 1) / (new_triangle[8] - new_triangle[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle + 8);

				_mm_store_ps(new_triangle, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto x_axis_less;

			}

		}
		if (bool_res_arr[1]) {

			if (bool_res_arr[2]) {

				// 1 - 0

				k = (vertices[0] - 1) / (vertices[0] - vertices[4]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				// 2 - 0

				k = (vertices[0] - 1) / (vertices[0] - vertices[8]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto x_axis_less;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 1 - 2 triangle

				k = (vertices[8] - 1) / (vertices[8] - vertices[4]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 4));

				// vertex 1 - 0 new trianle

				k = (new_triangle[0] - 1) / (new_triangle[0] - new_triangle[4]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle);

				_mm_store_ps(new_triangle + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 4)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto x_axis_less;

			}

		}
		if (bool_res_arr[2]) {

			alignas(16) float new_triangle[12];
			_mm_store_ps(new_triangle, _mm_load_ps(vertices));
			_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
			_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

			// 2 - 0
			k = (vertices[0] - 1) / (vertices[0] - vertices[8]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(vertices);

			_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

			_mm_store_ps(new_triangle, _mm_load_ps(vertices + 8));

			// 2 - 1 new triangle

			k = (new_triangle[4] - 1) / (new_triangle[4] - new_triangle[8]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(new_triangle + 4);

			_mm_store_ps(new_triangle + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 8)), k128)));
			
			clipTriangle(screen, new_triangle, color);

		}



		//x axis / < -1 ____####################################

		x_axis_less:

		bool_res = _mm_cmplt_ps(_mm_set_ps(0, vertices[8], vertices[4], vertices[0]), set_1_inv);

		if (bool_res_arr[0]) {

			if (bool_res_arr[1]) {

				if (bool_res_arr[2]) {

					return;

				}

				// vertex 0 - 2

				k = (vertices[8] + 1) / (vertices[8] - vertices[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// vertex 1 - 2

				k = (vertices[8] + 1) / (vertices[8] - vertices[4]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				goto y_axis_large;

			}

			if (bool_res_arr[2]) {

				if (bool_res_arr[1]) {

					return;

				}

				// 0 - 1

				k = (vertices[4] + 1) / (vertices[4] - vertices[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// 2 - 1

				k = (vertices[4] + 1) / (vertices[4] - vertices[8]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto y_axis_large;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 0 - 1 triangle

				k = (vertices[4] + 1) / (vertices[4] - vertices[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices));

				// vertex 0 - 2 new trianle

				k = (new_triangle[8] + 1) / (new_triangle[8] - new_triangle[0]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle + 8);

				_mm_store_ps(new_triangle, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto y_axis_large;

			}

		}
		if (bool_res_arr[1]) {

			if (bool_res_arr[2]) {

				// 1 - 0

				k = (vertices[0] + 1) / (vertices[0] - vertices[4]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				// 2 - 0

				k = (vertices[0] + 1) / (vertices[0] - vertices[8]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto y_axis_large;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 1 - 2 triangle

				k = (vertices[8] + 1) / (vertices[8] - vertices[4]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 4));

				// vertex 1 - 0 new trianle

				k = (new_triangle[0] + 1) / (new_triangle[0] - new_triangle[4]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle);

				_mm_store_ps(new_triangle + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 4)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto y_axis_large;

			}

		}
		if (bool_res_arr[2]) {

			alignas(16) float new_triangle[12];
			_mm_store_ps(new_triangle, _mm_load_ps(vertices));
			_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
			_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

			// 2 - 0
			k = (vertices[0] + 1) / (vertices[0] - vertices[8]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(vertices);

			_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

			_mm_store_ps(new_triangle, _mm_load_ps(vertices + 8));

			// 2 - 1 new triangle

			k = (new_triangle[4] + 1) / (new_triangle[4] - new_triangle[8]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(new_triangle + 4);

			_mm_store_ps(new_triangle + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 8)), k128)));

			clipTriangle(screen, new_triangle, color);

		}



	

		//y axis / > 1 ____####################################

		y_axis_large:

		bool_res = _mm_cmpgt_ps(_mm_set_ps(0, vertices[9], vertices[5], vertices[1]), set_1);

		if (bool_res_arr[0]) {

			if (bool_res_arr[1]) {

				if (bool_res_arr[2]) {

					return;

				}

				// vertex 0 - 2

				k = (vertices[9] - 1) / (vertices[9] - vertices[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// vertex 1 - 2

				k = (vertices[9] - 1) / (vertices[9] - vertices[5]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				goto x_axis_less;

			}

			if (bool_res_arr[2]) {

				if (bool_res_arr[1]) {

					return;

				}

				// 0 - 1

				k = (vertices[5] - 1) / (vertices[5] - vertices[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// 2 - 1

				k = (vertices[5] - 1) / (vertices[5] - vertices[9]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto x_axis_less;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 0 - 1 triangle

				k = (vertices[5] - 1) / (vertices[5] - vertices[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices));

				// vertex 0 - 2 new trianle

				k = (new_triangle[9] - 1) / (new_triangle[9] - new_triangle[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle + 8);

				_mm_store_ps(new_triangle, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto x_axis_less;

			}

		}
		if (bool_res_arr[1]) {

			if (bool_res_arr[2]) {

				// 1 - 0

				k = (vertices[1] - 1) / (vertices[1] - vertices[5]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				// 2 - 0

				k = (vertices[1] - 1) / (vertices[1] - vertices[9]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto x_axis_less;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 1 - 2 triangle

				k = (vertices[9] - 1) / (vertices[9] - vertices[5]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 4));

				// vertex 1 - 0 new trianle

				k = (new_triangle[1] - 1) / (new_triangle[1] - new_triangle[5]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle);

				_mm_store_ps(new_triangle + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 4)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto x_axis_less;

			}

		}
		if (bool_res_arr[2]) {

			alignas(16) float new_triangle[12];
			_mm_store_ps(new_triangle, _mm_load_ps(vertices));
			_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
			_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

			// 2 - 0
			k = (vertices[1] - 1) / (vertices[1] - vertices[9]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(vertices);

			_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

			_mm_store_ps(new_triangle, _mm_load_ps(vertices + 8));

			// 2 - 1 new triangle

			k = (new_triangle[5] - 1) / (new_triangle[5] - new_triangle[9]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(new_triangle + 4);

			_mm_store_ps(new_triangle + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 8)), k128)));

			clipTriangle(screen, new_triangle, color);

		}



		//y axis / < -1 ____####################################

	y_axis_less:

		bool_res = _mm_cmplt_ps(_mm_set_ps(0, vertices[9], vertices[5], vertices[1]), set_1_inv);

		if (bool_res_arr[0]) {

			if (bool_res_arr[1]) {

				if (bool_res_arr[2]) {

					return;

				}

				// vertex 0 - 2

				k = (vertices[9] + 1) / (vertices[9] - vertices[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// vertex 1 - 2

				k = (vertices[9] + 1) / (vertices[9] - vertices[5]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				goto z_axis_large;

			}

			if (bool_res_arr[2]) {

				if (bool_res_arr[1]) {

					return;

				}

				// 0 - 1

				k = (vertices[5] + 1) / (vertices[5] - vertices[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				// 2 - 1

				k = (vertices[5] + 1) / (vertices[5] - vertices[9]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto z_axis_large;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 0 - 1 triangle

				k = (vertices[5] + 1) / (vertices[5] - vertices[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 4);

				_mm_store_ps(vertices, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices)), k128)));

				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices));

				// vertex 0 - 2 new trianle

				k = (new_triangle[9] + 1) / (new_triangle[9] - new_triangle[1]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle + 8);

				_mm_store_ps(new_triangle, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto z_axis_large;

			}

		}
		if (bool_res_arr[1]) {

			if (bool_res_arr[2]) {

				// 1 - 0

				k = (vertices[1] + 1) / (vertices[1] - vertices[5]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				// 2 - 0

				k = (vertices[1] + 1) / (vertices[1] - vertices[9]);
				k128 = _mm_set_ps(k, k, k, k);

				_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

				goto z_axis_large;

			}

			else {

				alignas(16) float new_triangle[12];
				_mm_store_ps(new_triangle, _mm_load_ps(vertices));
				_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

				// 1 - 2 triangle

				k = (vertices[9] + 1) / (vertices[9] - vertices[5]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(vertices + 8);

				_mm_store_ps(vertices + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 4)), k128)));

				_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 4));

				// vertex 1 - 0 new trianle

				k = (new_triangle[1] + 1) / (new_triangle[1] - new_triangle[5]);
				k128 = _mm_set_ps(k, k, k, k);
				vector128_buff = _mm_load_ps(new_triangle);

				_mm_store_ps(new_triangle + 4, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 4)), k128)));

				clipTriangle(screen, new_triangle, color);

				goto z_axis_large;

			}

		}
		if (bool_res_arr[2]) {

			alignas(16) float new_triangle[12];
			_mm_store_ps(new_triangle, _mm_load_ps(vertices));
			_mm_store_ps(new_triangle + 4, _mm_load_ps(vertices + 4));
			_mm_store_ps(new_triangle + 8, _mm_load_ps(vertices + 8));

			// 2 - 0
			k = (vertices[1] + 1) / (vertices[1] - vertices[9]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(vertices);

			_mm_store_ps(vertices + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(vertices + 8)), k128)));

			_mm_store_ps(new_triangle, _mm_load_ps(vertices + 8));

			// 2 - 1 new triangle

			k = (new_triangle[5] + 1) / (new_triangle[5] - new_triangle[9]);
			k128 = _mm_set_ps(k, k, k, k);
			vector128_buff = _mm_load_ps(new_triangle + 4);

			_mm_store_ps(new_triangle + 8, _mm_sub_ps(vector128_buff, _mm_mul_ps(_mm_sub_ps(vector128_buff, _mm_load_ps(new_triangle + 8)), k128)));

			clipTriangle(screen, new_triangle, color);

		}




	z_axis_large:



		_fillTriangle(screen, vertices, color);

		//#####################################

	}

	void fillTriangle(Screen* screen, float* vertices, unsigned color) {

		clipTriangle(screen, vertices, color);

	}

	/*void _drawHLine(Screen* screen, int x0, int x1, int y0, unsigned color) {

		unsigned* pixels = (*screen).pixels;
		pixels = pixels + (*screen).width * y0;

		if (x0 < x1) {

			pixels += x0;

			while (x0 < x1) {

				pixels[x0] = color; ++x0;

			}
			return;

		}
		 pixels += x1;

		while (x1 < x0) {

			pixels[x1] = color; ++x1;

		}

	}*/

}

#endif