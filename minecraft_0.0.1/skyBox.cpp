#include "skyBox.h"


namespace GL {


	SkyBox* skyBoxLoad(const char* path) {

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

				}

				GL_TOOLS::freeStrArr(strdiv);

			}

		}

		fclose(file);

		SkyBox* sky = new SkyBox;

		(*sky).countVertices = coordsCount;

		(*sky).countUv = uvCount;

		(*sky).countTriangles = trianglesCount;

		//ВЫДЕЛЕНИЕ ПАМЯТИ ПОД МАССИВ КООРДИНАТ И ПОД МАССИВ ПРОЕЦИРОВАННЫХ КООРДИНАТ ВИДА (X0, Y0, Z0, W0, ... , XN, YN, ZN, WN);

		(*sky).vertices = (__m128*)_mm_malloc(sizeof(__m128) * coordsCount, 64);
		(*sky).pVertices = (__m128*)_mm_malloc(sizeof(__m128) * coordsCount, 64);

		(*sky).uv = (float*)_mm_malloc(sizeof(float) * uvCount * 2, 64); // ВИД НОРМАЛИ ПОДОБЕН ВИДЦУ КООРДИНАТАМ ВЕКТОРА

		(*sky).indices = (int*)_mm_malloc(sizeof(int) * trianglesCount * 3 * 2, 64); // количество треугольников * 3 вершины треугольника * количество компонент, для которых выделены отдельные массивы.


		file = fopen(path, "r");

		// ВРЕМЕННЫЕ УКАЗАТЕЛИ НА МАССИВЫ С КОМПОНЕНТАМИ ВЕРШИН И ИНДЕКСАМИ НА КОМПОНЕНТЫ ВЕРШИН.

		__m128
			* coords = (*sky).vertices;

		float
			* uv = (*sky).uv;

		int* indices = (*sky).indices;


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

					 
					if (flag[0] == 'f') {

						char** verticesStr[4]{

							GL_TOOLS::divStr(strdiv[1], '/'),
							GL_TOOLS::divStr(strdiv[2], '/'),
							GL_TOOLS::divStr(strdiv[3], '/'),
							GL_TOOLS::divStr(strdiv[4], '/')

						};

						indices[0] = GL_TOOLS::strToFloat(verticesStr[0][0]) - 1;
						indices[1] = uvCount ? GL_TOOLS::strToFloat(verticesStr[0][1]) - 1 : 0;

						indices += 2;

						indices[0] = GL_TOOLS::strToFloat(verticesStr[1][0]) - 1;
						indices[1] = uvCount ? GL_TOOLS::strToFloat(verticesStr[1][1]) - 1 : 0;


						indices += 2;

						indices[0] = GL_TOOLS::strToFloat(verticesStr[2][0]) - 1;
						indices[1] = uvCount ? GL_TOOLS::strToFloat(verticesStr[2][1]) - 1 : 0;


						indices += 2;

						if (verticesStr[3]) {

							indices[0] = GL_TOOLS::strToFloat(verticesStr[3][0]) - 1;
							indices[1] = uvCount ? GL_TOOLS::strToFloat(verticesStr[3][1]) - 1 : 0;

							indices += 2;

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
						uv[1] = GL_TOOLS::strToFloat(strdiv[2]);
						uv += 2;
						GL_TOOLS::freeStrArr(strdiv);
						continue;
					}


				}

			
			}

		}

		fclose(file);



		return sky;

	}



}