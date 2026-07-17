#include "obj_model.h"

namespace GL {


	void OBJ_ModelDestroy(OBJ_Model* model) {

		Mesh* mesh = (*model).mesh;

		_mm_free((*mesh).coords128);
		_mm_free((*mesh).coordsBuffer128);
		_mm_free((*mesh).coordsUV);
		_mm_free((*mesh).indices);
		_mm_free((*mesh).lightIntensity);
		_mm_free((*mesh).normals128);
		_mm_free((*mesh).normalsBuffer128);

		delete mesh;

	}

	OBJ_Model* OBJ_ModelLoad(const char* path) {

		char str[1024];
		char** strdiv;
		unsigned flagLen, divCount;
		char flag;

		FILE* file = fopen(path, "r");

		if (!file) { std::cout << std::endl << "graphic module : obj file not find" << std::endl; return 0; }

		int
			uvCount = 0,
			coordsCount = 0,
			normalsCount = 0,
			trianglesCount = 0;

		//std::cout << file;

		//		- определение размера памяти, которю нужно выделить под каждую компоненту веришны модели (координаты, текстурные координатыф и нормали)
		//		- строка делится на подстроки strDiv(str,' '). делителем является символ пробела. 
		//		- проверяется количестов подстрок для случая пустой строки, или строки , которая нам не подходит - divCount = strArrSize(strdiv)
		//		- в отдельную переменную сохраняется первая подстрока flag = strdiv[0].   и ее размер для проверки условий flagLen = strLen(strdiv[0])
		//		- данный алгоритм применяется к каждой строке файла, определяя какие строки какие данные содержат

		while (fgets(str, 1024, file)) {

			strdiv = GL_TOOLS::divStr(str, ' ');
			divCount = GL_TOOLS::strArrSize(strdiv);
			flagLen = GL_TOOLS::strLen(strdiv[0]);
			char* flag = strdiv[0];

			if (divCount) {

				if (flagLen == 1 && divCount >= 4) {

					if (flag[0] == 'v') {

						++coordsCount;

					}

					if (flag[0] == 'f') {

						if (divCount == 5) {

							trianglesCount += 2;

						}
						else {

							++trianglesCount;

						}

					}

				}

				if (flagLen == 2 && divCount >= 3) {

					if (flag[0] == 'v' && flag[1] == 't') {

						++uvCount;

					}

					if (flag[0] == 'v' && flag[1] == 'n') {

						++normalsCount;

					}


				}

				GL_TOOLS::freeStrArr(strdiv);

			}

		}

		fclose(file);

		OBJ_Model* model = new OBJ_Model;

		(*model).mesh = new Mesh;

		Mesh* mesh = (*model).mesh;

		(*mesh).countVertices = coordsCount;

		(*mesh).countNormals = normalsCount;

		(*mesh).countUV = uvCount;

		(*mesh).countTriangles = trianglesCount;

		//ВЫДЕЛЕНИЕ ПАМЯТИ ПОД МАССИВ КООРДИНАТ И ПОД МАССИВ ПРОЕЦИРОВАННЫХ КООРДИНАТ ВИДА (X0, Y0, Z0, W0, ... , XN, YN, ZN, WN);

		(*mesh).coords128 = (__m128*)_mm_malloc(sizeof(__m128) * coordsCount, 64);
		(*mesh).coordsBuffer128 = (__m128*)_mm_malloc(sizeof(__m128) * coordsCount, 64);

		(*mesh).normals128 = (__m128*)_mm_malloc(sizeof(__m128) * normalsCount, 64); // ВИД НОРМАЛИ ПОДОБЕН ВИДЦУ КООРДИНАТАМ ВЕКТОРА. ИСПОЛЬЗУЕТСЯ ДЛЯ РАСЧЕТА ИНТЕНСИВНОСТИ ИСВЕЩЕННОСТИ ВЕРШИН.
		(*mesh).normalsBuffer128 = (__m128*)_mm_malloc(sizeof(__m128) * normalsCount, 64);

		(*mesh).coordsUV = (float*)_mm_malloc(sizeof(float) * uvCount * 2, 64); 

		(*mesh).indices = (int*)_mm_malloc(sizeof(int) * trianglesCount * 3 * 4, 64); // количество треугольников * 3 вершины треугольника * количество компонент, для которых выделены отдельные массивы.

		(*mesh).lightIntensity = (float*)_mm_malloc(sizeof(float) * trianglesCount * 3, 64);



		file = fopen(path, "r");

		// ВРЕМЕННЫЕ УКАЗАТЕЛИ НА МАССИВЫ С КОМПОНЕНТАМИ ВЕРШИН И ИНДЕКСАМИ НА КОМПОНЕНТЫ ВЕРШИН.

		__m128
			* coords = (*mesh).coords128,
			* normals = (*mesh).normals128;

		float
			* uv = (*mesh).coordsUV;

		int* indices = (*mesh).indices;


		while (fgets(str, 1024, file)) {

			strdiv = GL_TOOLS::divStr(str, ' ');
			divCount = GL_TOOLS::strArrSize(strdiv);
			flagLen = GL_TOOLS::strLen(strdiv[0]);
			char* flag = strdiv[0];

			if (divCount) {

				if (flagLen == 1 && divCount >= 4) {

					if (flag[0] == 'v') {

						*coords = _mm_set_ps(1.f, GL_TOOLS::strToFloat(strdiv[3]), GL_TOOLS::strToFloat(strdiv[2]), GL_TOOLS::strToFloat(strdiv[1]));
						++coords;
						GL_TOOLS::freeStrArr(strdiv);
						continue;


					}

					//ОБРАБОТКА ГРАНЕЙ. ГРАНИ В ФАЙЛАХ ОБЖ ПРЕДСТАВЛЕНЫ ИНДЕКСАМИ НА СООТВЕТСТВУЮЩИЕ МАССИВЫ КОМПОНЕНТ ДЛЯ КАЖДОЙ ВЕРШИНЫ 
					//  F (ИНДЕКС КООРДИНАТ / ИНДЕКС НОРМАЛЕЙ, ЕСЛИ ЕСТЬ, ИЛИ ИНДЕКС ТЕКСТУР, ЕСЛИ НЕТУ ИНДЕКСА НОРМАЛЕЙ / ИНДЕКС ТЕКСТУР. 
					//	НАПРИМЕР F 0/1/2 3/4/5 6/7/8
					// ПРИМЕР ВЫШЕ ОПИСЫВАЕТ ГРАНЬ С ТРЕМЯ ВЕРИШИНАМИ. ИНДЕКСЫ КООРДИНАТ : (0, 3, 6). ИНДЕКСЫ НОРМАЛЕЙ : (1, 4, 7). ИТД...
					// ЕСЛИ НЕТУ ИНДЕКСА НОРМАЛЕЙ, ТО ДВЕ КОМПОНЕНТЫ БУДУТ ОТДЕЛЕНЕЫ ДРУГ ОТ ДРУГА ДВУМЯ СЛЕШАМИ, ЕСЛИ СЛЕШ ОДИН - НЕТУ ТЕКСТУРНЫХ ИНДЕКСОВ.
					//	F 1/2 3/4 5/6 - НЕТУ ТЕКСТУРНЫХ ИНДЕКСОВ. F 1//2 3//4 5//6 - НЕТУ ИНДЕКСОВ НОРМАЛЕЙ.

					if (flag[0] == 'f') {

						char** verticesStr[4]{

							GL_TOOLS::divStr(strdiv[1], '/'),
							GL_TOOLS::divStr(strdiv[2], '/'),
							GL_TOOLS::divStr(strdiv[3], '/'),
							GL_TOOLS::divStr(strdiv[4], '/')

						};



						/*alignas(16) int verticesFloat[4][4]{

							{GL_TOOLS::strToFloat(verticesStr[0][0]) - 1,		uvCount ? GL_TOOLS::strToFloat(verticesStr[0][1]) - 1 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[0][2]) : 0) - 1 , !uvCount ? 0 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[0][2]) - 1 : 0)	,	0},
							{GL_TOOLS::strToFloat(verticesStr[1][0]) - 1,		uvCount ? GL_TOOLS::strToFloat(verticesStr[1][1]) - 1 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[1][2]) : 0) - 1 , !uvCount ? 0 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[1][2]) - 1 : 0)	,	0},
							{GL_TOOLS::strToFloat(verticesStr[2][0]) - 1,		uvCount ? GL_TOOLS::strToFloat(verticesStr[2][1]) - 1 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[2][2]) : 0) - 1 ,  !uvCount ? 0 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[2][2]) - 1 : 0)	,	0},
							{verticesStr[3] ? (GL_TOOLS::strToFloat(verticesStr[3][0]) - 1) : 0,	verticesStr[3] ? (uvCount ? GL_TOOLS::strToFloat(verticesStr[3][1]) - 1 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[3][2]) : 0) - 1 ) : 0, verticesStr[3] ? (!uvCount ? 0 : (normalsCount ? GL_TOOLS::strToFloat(verticesStr[3][2]) - 1 : 0)) : 0	,	0}

						};*/

						alignas(16) int verticesFloat[4][4] = { 0 };

						for (int i = 0; i < (verticesStr[3] ? 4 : 3); ++i) {
							int components = GL_TOOLS::strArrSize(verticesStr[i]);

							// Индекс координат (обязательно есть)
							verticesFloat[i][0] = GL_TOOLS::strToFloat(verticesStr[i][0]) - 1;

							// Индекс UV (если есть)
							if (components >= 2 && uvCount > 0) {
								verticesFloat[i][1] = GL_TOOLS::strToFloat(verticesStr[i][1]) - 1;
							}

							// Индекс нормалей (если есть)
							if (components >= 3 && normalsCount > 0) {
								verticesFloat[i][2] = GL_TOOLS::strToFloat(verticesStr[i][2]) - 1;
							}
						}

						_mm_store_ps((float*)indices, _mm_load_ps((float*)verticesFloat[0]));
						_mm_store_ps((float*)indices + 4, _mm_load_ps((float*)verticesFloat[1]));
						_mm_store_ps((float*)indices + 8, _mm_load_ps((float*)verticesFloat[2]));

						indices += 12;

						if (verticesStr[3]) {

							_mm_store_ps((float*)indices, _mm_load_ps((float*)verticesFloat[2]));
							_mm_store_ps((float*)indices + 4, _mm_load_ps((float*)verticesFloat[3]));
							_mm_store_ps((float*)indices + 8, _mm_load_ps((float*)verticesFloat[0]));

							indices += 12;

						}


						GL_TOOLS::freeStrArr(verticesStr[0]);
						GL_TOOLS::freeStrArr(verticesStr[1]);
						GL_TOOLS::freeStrArr(verticesStr[2]);
						GL_TOOLS::freeStrArr(verticesStr[3]);
						GL_TOOLS::freeStrArr(strdiv);
						continue;

					}

				}

				if (flagLen == 2 && divCount >= 3) {

					if (flag[0] == 'v' && flag[1] == 't') {

						uv[0] = GL_TOOLS::strToFloat(strdiv[1]);
						uv[1] = 1.0f - GL_TOOLS::strToFloat(strdiv[2]); // Инверсия V
						uv += 2;
						GL_TOOLS::freeStrArr(strdiv);
						continue;

					}

					if (flag[0] == 'v' && flag[1] == 'n') {

						*normals = _mm_set_ps(0.f, GL_TOOLS::strToFloat(strdiv[3]), GL_TOOLS::strToFloat(strdiv[2]), GL_TOOLS::strToFloat(strdiv[1]));
						++normals;
						GL_TOOLS::freeStrArr(strdiv);
						continue;

					}


				}

				//freeStrArr(strdiv);

			}

		}

		fclose(file);



		return model;

	}

	//inline void loadTriangle(GL::Triangle* tmpTriagnle, )

	inline void showV(float* v) {

		std::cout << " v: " << v[0] << " ; " << v[1] << " ; " << v[2] << " ; " << v[3] << std::endl;

	}

	void OBJ_ModelRender(OBJ_Model* model, Camera* camera, __m128* modelMatrix, Texture* texture) {

		Mesh* mesh = (*model).mesh;

		static const __m128 lightPos = _mm_setr_ps(10.f, 10.f, 10.f, 0.f);

		int countNormals = (*mesh).countNormals,
			countVertices = (*mesh).countVertices,
			countTriangles = (*mesh).countTriangles;

		__m128
			* coords = (*mesh).coords128,
			* projectedCoords = (*mesh).coordsBuffer128,
			* normals = (*mesh).normals128,
			* modelNormals = (*mesh).normalsBuffer128;

		float
			* uv = (*mesh).coordsUV,
			* light = (*mesh).lightIntensity;

			int * indices = (*mesh).indices;

		__m128* MVP_Matrix = (__m128*) GL::alloc(sizeof(__m128) * 4);

		//вычисляю комбинацию матриц модели, вида и проекции.
		// умножение производится в обратном порядке, так как операции некоммутативны и для их линейной комбинации требуется обратный порядок.

		//__m128 r0 = cameraGetviewMatrix(camera)[0],
			//r1 = cameraGetviewMatrix(camera)[1],
			//r2 = cameraGetviewMatrix(camera)[2],
			//r3 = cameraGetviewMatrix(camera)[3];

		//alignas(16) float vv[4];

		//_mm_store_ps(vv, r0);
		//showV(vv);
		///_mm_store_ps(vv, r1);
		//showV(vv);
		//_mm_store_ps(vv,r2);
		//showV(vv);
		//_mm_store_ps(vv, r3);
		//showV(vv);

			GL_MATH::mulMatrix128Matrix128(
				modelMatrix,
				cameraGetviewMatrix(camera),
				MVP_Matrix
			);

			GL_MATH::mulMatrix128Matrix128(
				MVP_Matrix,
				cameraGetProjectionMatrix(camera),
				MVP_Matrix
			);


		// расчет нормалей модельного пространства

		//__m128* nModelMatrix = (__m128*) GL::alloc(sizeof(__m128) * 4);
		//GL_MATH::invTransposeMatrix128(modelMatrix, nModelMatrix);

		//for (int i = 0; i < countNormals; i ++) {

			//__m128 modelNormal = GL_MATH::mulVector128Matrix128(normals[i], nModelMatrix[0], nModelMatrix[1], nModelMatrix[2], nModelMatrix[3]);

			//light[i] = GL_MATH::mulVector128Vector128Scalar(GL_MATH::normalizeVector128(modelNormal), GL_MATH::normalizeVector128(lightPos));


		//}

		//countVertices <<= 2;

		//std::cout << "model : " << std::endl;
		//GL_MATH::showM(modelMatrix);

		//std::cout << "camera : " << std::endl;
		//GL_MATH::showM(cameraGetViewProjectionMatrix(camera));

		//std::cout << "mvp : " << std::endl;
		//GL_MATH::showM(MVP_Matrix);

		__m128
			MVP_r0 = MVP_Matrix[0],
			MVP_r1 = MVP_Matrix[1],
			MVP_r2 = MVP_Matrix[2],
			MVP_r3 = MVP_Matrix[3];

		for (int i = 0; i < countVertices; i ++) {

			//std::cout << " coords : " << coords[i] << " ; " << coords[i + 1] << " ; " << coords[i + 2] << " ; " << coords[i + 3] << std::endl;

			projectedCoords[i] = GL_MATH::mulVector128Matrix128(coords[i], MVP_r0, MVP_r1, MVP_r2, MVP_r3);

			 
			//std::cout << " pcoords : " << projectedCoords[i] << " ; " << projectedCoords[i + 1] << " ; " << projectedCoords[i + 2] << " ; " << projectedCoords[i + 3] << std::endl;

		}

		GL::Triangle tmpTriangle;
		__m128
			*tmpV = &(*tmpTriangle.v0).data128,
			*tmpAttrs = &(*tmpTriangle.attr_0).data128;
		__m128 inv_w; int index_uv = 0;

		//int index_v = 0, index_uv = 0;

		//countTriangles *= 12;

		for (int i = 0; i < countTriangles; i++) {

			//___V_0

			tmpV[0] = projectedCoords[indices[0]];
		
			index_uv = indices[1] << 1;

			tmpAttrs[0] = _mm_setr_ps(uv[index_uv], uv[index_uv + 1],0.f, 1.f);

			//std::cout << "----------------" << std::endl;
			//std::cout << "u/v : " << uv[index_uv] << " ; " << uv[index_uv + 1] << std::endl;
			//___V_1

			tmpV[1] = projectedCoords[indices[4]];

			index_uv = indices[5] << 1;

			tmpAttrs[1] = _mm_setr_ps(uv[index_uv], uv[index_uv + 1], 0.f, 1.f);
			//std::cout << "u/v : " << uv[index_uv] << " ; " << uv[index_uv + 1] << std::endl;

			//___V_2

			tmpV[2] = projectedCoords[indices[8]];

			index_uv = indices[9] << 1;

			tmpAttrs[2] = _mm_setr_ps(uv[index_uv], uv[index_uv + 1], 0.f, 1.f);
			//std::cout << "u/v : " << uv[index_uv] << " ; " << uv[index_uv + 1] << std::endl;
			//std::cout << "----------------" << std::endl;

			indices += 12;

			//std::cout << 1;

			 

			GL::renderTriangle((*camera).screen, &tmpTriangle, texture);

			 

			//std::cout << 1;

		}
		

	}

}


//float diff = (GL_MATH::mulVector128Vector128Scalar(GL_MATH::normalizeVector128(modelNormal), GL_MATH::normalizeVector128(lighPos));
//diff = diff < 0 ? 0 : diff;
//__m128i diffLight = _mm_castps_si128(_mm_mul_ps(_mm_castsi128_ps(lightColor), _mm_load1_ps(&diff)));
//__m128i vColor = _mm_mul_epi32(_mm_add_epi32(ambientLight, diffLight), baseColor);