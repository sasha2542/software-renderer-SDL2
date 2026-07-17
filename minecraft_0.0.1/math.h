#ifndef MATH_H
#define MATH_H
#include<xmmintrin.h>
#include<cmath>
#include<intrin.h>
#include <iostream>

// MATH VALUES
 
#define TABLE_SIZE  4096
#define TABLE_STEP 0.1f
#define PI 3.14159

//-------------------



// MATH FUNCTIONS

namespace GL_MATH {

	extern float* sinTable;
	extern float* cosTable;
	extern void (*mulVector4fMatrix4f) (const float* v, const float* m, float* vRes);
	extern float (*scalarMulVector4fVector4f) (const float* v, const float* v1);


	void mathInit();

	void mathDestroy();

	bool sse4_1Supported();

	void copyMatrix4f(const float* a, float* b);

	float* createMatrix4f(float value = 0);

	float* createVector4f(float a, float b, float c, float d);

	void addVector4fVector4f(const float* v, const float* v1, float* vRes);

	float* createVoidMatrix4f();

	void destroyMatrix4f(float* m);

	void mulMatrix4fMatrix4f(const float* m, const float* m1, float* mRes);

	void mulVector4fVector4f(const float* v0, const float* v1, float* vRes);

	void mulVectorMatrix_SSE4_2(const float* v, const float* matrix, float* vRes);

	void mulVectorMatrix_NoSSE4_2(const float* v, const float* m, float* vRes);

	void normalizeVector4f(float* v);

	float scalarMulVector4fVector4f_SSE4_1(const float* v, const float* v1);

	float scalarMulVector4fVector4f_NO_SSE4_1(const float* v, const float* v1);

	float sin(float value);

	float cos(float value);

	void subVector4fVector4f(float* v0, float* v1, float* vRes);

	void transposMatrix4f(const float* m, float* m1);

	void normalize_angle_sse(float* angles);

	float normalize_angle(float angle);

	float mulVector128Vector128Scalar(__m128 v, __m128 v1);

	__m128 mulVector128Matrix128(__m128 v, __m128 r0, __m128 r1, __m128 r2, __m128 r3);

	void mulMatrix128Matrix128(__m128* m, __m128* m1, __m128* mRes);

	void invTransposeMatrix128(__m128*, __m128*);

	__m128 normalizeVector128(__m128 v);

	inline void showM(float* m) {

		std::cout << std::endl << "matrix :" << std::endl
			<< m[0] << " ; " << m[1] << " ; " << m[2] << " ; " << m[3] << std::endl
			<< m[4] << " ; " << m[5] << " ; " << m[6] << " ; " << m[7] << std::endl
			<< m[8] << " ; " << m[9] << " ; " << m[10] << " ; " << m[11] << std::endl
			<< m[12] << " ; " << m[13] << " ; " << m[14] << " ; " << m[15] << std::endl;

	}

	inline void showV(float* v) {

		std::cout << std::endl << " v : " << v[0] << " ; " << v[1] << " ; " << v[2] << " ; " << v[3] << std::endl;

	}

}


#endif


