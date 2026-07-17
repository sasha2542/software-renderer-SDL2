#ifndef GRAPHICMATRIX_H
#define GRAPHICMATRIX_H
#include "math.h"

namespace GL_MATH {

	void rotationXYZMatrixUpdate(float* m, float x, float y, float z);

	void rotationXYZMatrix128Update(__m128* m, float x, float y, float z);

	void moveMatrixUpdate(float* m, float x, float y, float z);

	void moveMatrix128Update(__m128* m, __m128 coords);

	void scaleMatrixUpdate(float* m, float scale);

	void scaleMatrix128Update(__m128* m, float scale);

	void rotationXYMatrixUpdate(float* m, float x, float y);

	void rotationXYMatrix128Update(__m128* m, float x, float y);

	// проекционная матрица, которая нормирует координаты по Х c учетом угла обзора (по У уже нормированы, так как окно принято высотой 1 и шириной х). 
	// так как высота и ширина окна равны 2, - значит отношение зет ближнего к стороне экрана ( 1 ) даст возможность его вычислить. так как сторона ровна 1, 
	// то зет ближнее будет равно 1/tg(a/2). a/2 - так как считаем для стороны равной 1, то есть пололвине экрана.
	// z - координата проецируется на отрезок (-1, 1) для теста глубины и сохраняется истинное значения в компоненту w для последнего этапа процирования ( деление на зет координату)

	void projectionMatrixUpdate(float* m, float aspect,float fov, float nearZ, float farZ);

	void projectionMatrix128Update(__m128* m, float aspect, float fov, float nearZ, float farZ);

	void viewMatrixUpdate(float* m, float* coords, float* angle);

	void viewMatrix128Update(__m128* m, __m128 coords, float* angle);

	void modelMatrixUpdate(float* m, float* coords, float* angles);

	void modelMatrix128Update(__m128* m, __m128 coords, float* angles, float scale = 1);

}


#endif