

#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include "graphic.h"
#include "frameMemoryAllocator.h"
#include <chrono>
#include "tools.h"
#include "texture.h"

void showV_int(int* v) {

	std::cout << std::endl << " v : " << v[0] << " ; " << v[1] << " ; " << v[2] << " ; " << v[3] << std::endl;

}

void showB(unsigned v) {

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


void showV128(__m128 v) {

	alignas(16) float vf[4];
	_mm_store_ps(vf, v);

	std::cout << "v128 : " << vf[0] << " ; " << vf[1] << " ; " << vf[2] << " ; " << vf[3] << std::endl;

} 

int main(int argv, char* arg[]) {

	GL::init();

	//GL::Screen* screen = GL::screenCreate(2240, 1240, "mc_0_0_1");
	GL::Screen* screen = GL::screenCreate(1600, 1240, "mc_0_0_1");
	GL::OBJ_Model* model = GL::OBJ_ModelLoad("ladder.obj");
	GL::OBJ_Model* model_box = GL::OBJ_ModelLoad("models/box/box.obj");
	GL::Texture* texture_box = GL::textureLoad("models/box/box_t.bmp");

	GL::OBJ_Model* model_chair = GL::OBJ_ModelLoad("models/chair/Chair.obj");
	GL::Texture* texture_chair = GL::textureLoad("models/chair/chair.bmp");

	GL::OBJ_Model* model_cheese = GL::OBJ_ModelLoad("models/cheese/Cheese.obj");
	GL::Texture* texture_cheese = GL::textureLoad("models/cheese/cheese.bmp");

	GL::OBJ_Model* model_grass = GL::OBJ_ModelLoad("models/grass/grass.obj");
	GL::Texture* texture_grass = GL::textureLoad("models/grass/grass_t.bmp");
	alignas(16) float angle_grass[4]{ 180,0,0,0 };
	__m128 coords_grass = _mm_setr_ps(0.f, 0.01f, -8.f, 1.f);

	GL::OBJ_Model* model_chest = GL::OBJ_ModelLoad("models/chest/chest.obj");
	GL::Texture* texture_chest = GL::textureLoad("models/chest/chest.bmp");

	GL::OBJ_Model* model_place = GL::OBJ_ModelLoad("models/place/place.obj");
	GL::Texture* texture_place = GL::textureLoad("models/place/place.bmp");
	alignas(16) float angle_place[4]{ 270,0,0,0 };
	__m128 coords_place = _mm_setr_ps(0.f, 0.f, -8.f, 1.f);


	GL::OBJ_Model* model_lib = GL::OBJ_ModelLoad("models/lib/lib.obj");
	GL::Texture* texture_lib = GL::textureLoad("models/lib/lib.bmp");
	alignas(16) float angle_lib[4]{ 270,0,-195,0 };
	__m128 coords_lib = _mm_setr_ps(0.9f, 2.f, 2.f, 1.f);

	GL::OBJ_Model* model_box_1 = GL::OBJ_ModelLoad("models/box_1/box_1.obj");
	GL::Texture* texture_box_1 = GL::textureLoad("models/box_1/box_1.bmp");
	alignas(16) float angle_box_1[4]{ 270,0,0,0 };
	__m128 coords_box_1 = _mm_setr_ps(7.f, 0.f, -8.f, 1.f);

	GL::OBJ_Model* model_sky = GL::OBJ_ModelLoad("models/sky/sky.obj");
	GL::Texture* texture_sky = GL::textureLoad("models/sky/sky.bmp");
	alignas(16) float angle_sky[4]{ 270,0,0,0 };
	__m128 coords_sky = _mm_setr_ps(7.f, 0.f, -31.f, 1.f);



	GL::Camera* camera = GL::cameraCreate(
		screen,
		_mm_setr_ps(0.f, 0.f, 0.f, 0.f),
		_mm_setr_ps(0.f, 0.f, 0.f, 0.f),
		70.f,
		0.2f, 
		1000.f
	);

	alignas(16) float model_angles[4]{ 0.f, 0.f, 0.f, 1.f };

	__m128 modelCoords = _mm_setr_ps(0.f, 0.f, 5.f, 1.f);

	__m128 modelCoords1 = _mm_setr_ps(10.f, 0.f, 2.f, 1.f);

	__m128 modelCoords2 = _mm_setr_ps(2.f, 0.f, 2.f, 1.f);

	__m128 modelCoords3 = _mm_setr_ps(-4.f, 0.f, 2.f, 1.f);

	__m128 modelCoords4 = _mm_setr_ps(-5.f, 0.f, 2.f, 1.f);

	__m128 modelCoords5 = _mm_setr_ps(-1.f, 0.f, 2.f, 1.f);

	__m128 modelCoords6 = _mm_setr_ps(2.5f, 0.f, 3.f, 1.f);

	__m128 modelCoords7 = _mm_setr_ps(4.f, 0.f, 85.f, 1.f);

	__m128 modelMatrix[4];

	GL_MATH::modelMatrix128Update(modelMatrix, modelCoords, model_angles);

	SDL_SetRelativeMouseMode(SDL_TRUE);

	const int size = 4000;
	//__m128 modelsCoordsArr[size];

	__m128* modelsCoordsArr = (__m128*) _mm_malloc(sizeof(__m128) * size, 64);
	int index = 0;
	float x = 0, z = 0, y = 3.f,
		r_rate = 1.f, c_rate = 1.f;


	for (int i = 0; i < std::sqrt(size) - 1; i++) {

		z += c_rate;
		x = 0;

		for (int j = 0; j < std::sqrt(size) - 1; j++) {

			x += r_rate;
			modelsCoordsArr[index] = _mm_setr_ps(x - 20, y, z - 20, 1.f);
			++index;

		}

	}

	
	SDL_Event events;
	bool run = true;
	bool keyState[1024]{};
	for (int i = 0; i < 1024; i++) {
		keyState[i] = 0;
	}
	float speedRate = 0.05;

	GL::Texture* texture = GL::textureLoad("ladder.bmp");


	alignas(16) float coords[12]{

		-1,-1,0,0,

		1,0,0,0,

		0,1,0,0

	};
	 

	while (run) {

		//GL::cameraRotation(camera, 1 * -0.1f, 0.5 * 0.1f);

		while (SDL_PollEvent(&events)) {

			switch (events.type) {

			case SDL_QUIT:

				run = false;

				break;

			case SDL_KEYDOWN:

				//unsigned code = events.key.keysym.scancode;

				keyState[events.key.keysym.scancode] = 1;

				break;

			case SDL_KEYUP:

				//code = events.key.keysym.scancode;

				keyState[events.key.keysym.scancode] = 0;

				break;

			case SDL_MOUSEMOTION:

				float x, y;

				x = events.motion.xrel;
				y = events.motion.yrel;

				GL::cameraRotation(camera, y * -0.1f, x * 0.1f);

			}

			//case 

		}

		if (keyState[SDL_SCANCODE_W]) {

			GL::cameraMove(camera, 0.f, 0.f, speedRate);

		}

		if (keyState[SDL_SCANCODE_S]) {

			GL::cameraMove(camera, 0.f, 0.f, -speedRate);

		}

		if (keyState[SDL_SCANCODE_A]) {

			GL::cameraMove(camera, -speedRate, 0.f, 0.f);

		}

		if (keyState[SDL_SCANCODE_D]) {

			GL::cameraMove(camera, speedRate, 0.f, 0.f);

		}

		if (keyState[SDL_SCANCODE_LSHIFT]) {

			GL::cameraMove(camera, 0.f, speedRate, 0.f);

		}
		if (keyState[SDL_SCANCODE_SPACE]) {

			GL::cameraMove(camera, 0.f, -speedRate, 0.f);

		}

		//model_angles[1] += 0.1f;
		auto begin = std::chrono::steady_clock::now();

		GL_MATH::normalize_angle_sse(model_angles);

		GL_MATH::normalize_angle_sse(angle_grass);
		GL_MATH::modelMatrix128Update(modelMatrix, coords_grass, angle_grass, 0.5f);
		GL::OBJ_ModelRender(model_grass, camera, modelMatrix, texture_grass);

		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords1, model_angles);
		GL::OBJ_ModelRender(model, camera, modelMatrix, texture);

		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords2, model_angles);
		GL::OBJ_ModelRender(model, camera, modelMatrix, texture);

		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords3, model_angles);
		GL::OBJ_ModelRender(model, camera, modelMatrix, texture);

		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords5, model_angles);
		GL::OBJ_ModelRender(model_chair, camera, modelMatrix, texture_chair);

		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords6, model_angles);
		GL::OBJ_ModelRender(model_box, camera, modelMatrix, texture_box);



		GL_MATH::normalize_angle_sse(angle_place);
		GL_MATH::modelMatrix128Update(modelMatrix, coords_place, angle_place);
		GL::OBJ_ModelRender(model_place, camera, modelMatrix, texture_place);

		GL_MATH::normalize_angle_sse(angle_box_1);
		GL_MATH::modelMatrix128Update(modelMatrix, coords_box_1, angle_box_1);
		GL::OBJ_ModelRender(model_box_1, camera, modelMatrix, texture_box_1);

		GL_MATH::normalize_angle_sse(angle_lib);
		GL_MATH::modelMatrix128Update(modelMatrix, coords_lib, angle_lib, 1.f);
		GL::OBJ_ModelRender(model_lib, camera, modelMatrix, texture_lib);

		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords4, model_angles);
		GL::OBJ_ModelRender(model_cheese, camera, modelMatrix, texture_cheese);
		GL_MATH::modelMatrix128Update(modelMatrix, modelCoords7, model_angles, 30.f);
		GL::OBJ_ModelRender(model_chest, camera, modelMatrix, texture_chest);

		GL_MATH::normalize_angle_sse(angle_sky);
		GL_MATH::modelMatrix128Update(modelMatrix, coords_sky, angle_sky, 5);
		GL::OBJ_ModelRender(model_sky, camera, modelMatrix, texture_sky);

		for (int i = 0; i < 3200; i++) {

			GL_MATH::modelMatrix128Update(modelMatrix, modelsCoordsArr[i], angle_grass, 0.5f);
			GL::OBJ_ModelRender(model_grass, camera, modelMatrix, texture_grass);

		}

		auto end = std::chrono::steady_clock::now();

		auto dt = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

		int dt_count = dt.count();
		 
		std::cout << dt_count << std::endl;

		GL::screenRender(screen);
 

		GL::screenClear(screen);

	}
	
	auto begin =  std::chrono::steady_clock::now();

	for (int i = 0; i < 100; i++) {

		GL_MATH::normalize_angle_sse(angle_lib);
		GL_MATH::modelMatrix128Update(modelMatrix, coords_lib, angle_lib);
		GL::OBJ_ModelRender(model_lib, camera, modelMatrix, texture_lib);
		GL::screenClear(screen);

	}

	auto end = std::chrono::steady_clock::now();

	auto dt = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

	int dt_count = dt.count();

	std::cout << "count" << dt_count / 1000 << std::endl;

	return 0;

}






/* */
