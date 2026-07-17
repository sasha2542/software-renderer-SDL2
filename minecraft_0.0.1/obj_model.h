#ifndef OBJ_MODEL
#define OBJ_MODEL
#define _CRT_SECURE_NO_WARNINGS
#include <xmmintrin.h>
#include <fstream>
#include "tools.h"
#include "gl_math_.h"
#include "camera.h"
#include "texture.h"
#include "scene.h"
#include <iostream>
#include "frameMemoryAllocator.h"
#include "render_triangle.h"

namespace GL {

	struct Scene;
	//extern struct Texture;

	struct Mesh {

		//должны быть выровнены по 16 байт

		__m128
			* coords128,
			* coordsBuffer128,
			* normals128,
			* normalsBuffer128;
			
		float
			* coordsUV,
			* lightIntensity;

		// ДЛЯ НОРМАЛЕЙ И ИНТЕНСИВНОСТИ СВЕТА СОЗДАНЫ БУФФЕРЫ, ТАК КАК НОРМАЛИ РАСЧИТЫВАЮТСЯ С ПОМОЩЬЮ МАТРИЦЫ МОДЕЛИ, А ОНА НЕ БУДЕТ МЕНЯТЬСЯ, ПОКА МОДЕЛЬ ОСТАЕТСЯ СТАТИЧНОЙ, А ИНТЕНСИВНОСТЬ СВЕТА РАСЧИТЫВАЕТСЯ ИСХОДЯ ИЗ НОРМАЛЕЙ И ПОЗИЦИИ ДИФФУЗНОГО ИСТОЧНИКА ОВЕЩЕНИЯ.
		// ЕСЛИ ИСТОЧНИК СВЕТА ТАК ЖЕ НЕ ИЗМЕНЯЕТ ПОЗИЦИЮ - ЗНАЧИТ МОЖНО ИСПОЛЬЗОВАТЬ ИНТЕНСИВНОСТЬ СВЕТА, КОТОРАЯ ХРАНИТСЯ В БУФФЕРЕ

		int
			* indices; // массив индексов, размер которого равен числу треугольников * 3(количество веришн треугольника) * количесво массивов компоненты вершины, на которые необходимо хранить индексы.
		// (v0_Index, n0_Index, uv0_Index, v1_Index, n1_index, uv1_index, ... , 

		int
			countVertices = 0, // количество координат для 1 точки количество будет равно 4
			countUV = 0,	// для одной точки количество будет равно 2
			countNormals = 0,	// для одной точки количество будет равно 4
			lightIntensitySize = 0,	//для одной точки количество будет равно 1
			countTriangles = 0;	// количество треугольников меша


	};


	struct OBJ_Model {

		Mesh* mesh;
		//Texture* textures;

	};


	OBJ_Model* OBJ_ModelLoad(const char* path);

	void OBJ_ModelDestroy(OBJ_Model* model);

	void OBJ_ModelRender(OBJ_Model* model, Camera* camera, __m128* modelMatrix, Texture* texture);
}

#endif