#include "math.h"

namespace GL_MATH{

	float* sinTable = 0x0;
	float* cosTable = 0x0;
	void (*mulVector4fMatrix4f) (const float* v, const float* m, float* vRes) = 0x0;
	float (*scalarMulVector4fVector4f) (const float* v, const float* v1) = 0x0;

void subVector4fVector4f(float* v0, float* v1, float* vRes) {

	_mm_store_ps(vRes, _mm_sub_ps(_mm_load_ps(v0), _mm_load_ps(v1)));

}

bool sse4_1Supported() {

	int info[4];
	__cpuid(info, 1);
	return (info[2] & (1 << 19));

}

void copyMatrix4f(const float* a, float* b) {

	_mm_store_ps(b, _mm_load_ps(a));
	_mm_store_ps(b + 4, _mm_load_ps(a + 4));
	_mm_store_ps(b + 8, _mm_load_ps(a + 8));
	_mm_store_ps(b + 12, _mm_load_ps(a + 12));

}

float* createMatrix4f(float value) {

	float* m = (float*)_mm_malloc(sizeof(float) * 16, 16);

	__m128 value_128 = _mm_set_ps(value, value, value, value);

	_mm_store_ps(m, value_128);
	_mm_store_ps(m + 4, value_128);
	_mm_store_ps(m + 8, value_128);
	_mm_store_ps(m + 12, value_128);

	return m;

}

void transposMatrix4f(const float* m, float* m1) {

	__m128
		c0 = _mm_setr_ps(m[0], m[4], m[8], m[12]),
		c1 = _mm_setr_ps(m[1], m[5], m[9], m[13]),
		c2 = _mm_setr_ps(m[2], m[6], m[10], m[14]),
		c3 = _mm_setr_ps(m[3], m[7], m[11], m[15]);

	_mm_store_ps(m1, c0);
	_mm_store_ps(m1 + 4, c1);
	_mm_store_ps(m1 + 8, c2);
	_mm_store_ps(m1 + 12, c3);

}

float* createVector4f(float a, float b, float c, float d) {

	float* vector = (float*)_mm_malloc(sizeof(float) * 4, 16);
	_mm_store_ps(vector, _mm_set_ps(d, c, b, a));
	return vector;

}

void addVector4fVector4f(const float* v, const float* v1, float* vRes) {

	_mm_store_ps(vRes, _mm_add_ps(_mm_load_ps(v), _mm_load_ps(v1)));

}

float* createVoidMatrix4f() {

	return  (float*)_mm_malloc(sizeof(float) * 16, 16);

}

void destroyMatrix4f(float* m) {

	_mm_free(m);

}

void mulMatrix4fMatrix4f(const float* m, const float* m1, float* m2) {

	const __m128
		row_m1_0 = _mm_load_ps(m1),
		row_m1_1 = _mm_load_ps(m1 + 4),
		row_m1_2 = _mm_load_ps(m1 + 8),
		row_m1_3 = _mm_load_ps(m1 + 12);

	_mm_store_ps(m2,

		_mm_add_ps(
			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m), row_m1_0),
				_mm_mul_ps(_mm_load1_ps(m + 1), row_m1_1)
			),

			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 2), row_m1_2),
				_mm_mul_ps(_mm_load1_ps(m + 3), row_m1_3)
			)
		)
	);

	_mm_store_ps(m2 + 4,

		_mm_add_ps(
			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 4), row_m1_0),
				_mm_mul_ps(_mm_load1_ps(m + 5), row_m1_1)
			),

			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 6), row_m1_2),
				_mm_mul_ps(_mm_load1_ps(m + 7), row_m1_3)
			)
		)
	);

	_mm_store_ps(m2 + 8,

		_mm_add_ps(
			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 8), row_m1_0),
				_mm_mul_ps(_mm_load1_ps(m + 9), row_m1_1)
			),

			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 10), row_m1_2),
				_mm_mul_ps(_mm_load1_ps(m + 11), row_m1_3)
			)
		)
	);

	_mm_store_ps(m2 + 12,

		_mm_add_ps(
			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 12), row_m1_0),
				_mm_mul_ps(_mm_load1_ps(m + 13), row_m1_1)
			),

			_mm_add_ps(
				_mm_mul_ps(_mm_load1_ps(m + 14), row_m1_2),
				_mm_mul_ps(_mm_load1_ps(m + 15), row_m1_3)
			)
		)
	);

}

void mulVector4fVector4f(const float* v0, const float* v1, float* v2) {

	_mm_store_ps(v2, _mm_mul_ps(_mm_load_ps(v0), _mm_load_ps(v1)));

}

void mulVectorMatrix_SSE4_2(const float* v, const float* m, float* v1) { // row - vector

	_mm_store_ps(

		v1,

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(_mm_load_ps(m), _mm_load1_ps(v)),

				_mm_mul_ps(_mm_load_ps(m + 4), _mm_load1_ps(v + 1))

			),

			_mm_add_ps(

				_mm_mul_ps(_mm_load_ps(m + 8), _mm_load1_ps(v + 2)),

				_mm_mul_ps(_mm_load_ps(m + 12), _mm_load1_ps(v + 3))

			)

		)

	);

}



void mulVectorMatrix_NoSSE4_2(const float* v, const float* m, float* v1) {

	_mm_store_ps(

		v1,

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(_mm_load_ps(m), _mm_load1_ps(v)),

				_mm_mul_ps(_mm_load_ps(m + 4), _mm_load1_ps(v + 1))

			),

			_mm_add_ps(

				_mm_mul_ps(_mm_load_ps(m + 8), _mm_load1_ps(v + 2)),

				_mm_mul_ps(_mm_load_ps(m + 12), _mm_load1_ps(v + 3))

			)

		)

	);

}

__m128 mulVector128Matrix128(__m128 v, __m128 r0, __m128 r1, __m128 r2, __m128 r3) {

	return

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)),
					r0
				),

				_mm_mul_ps(
					_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)),
					r1
				)
			),

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)),
					r2
				),

				_mm_mul_ps(
					_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)),
					r3)
			)

		);

}

void mulMatrix128Matrix128(__m128* m, __m128* m1, __m128* mRes) {

	__m128 row0 = m1[0], row1 = m1[1], row2 = m1[2], row3 = m1[3];

	mRes[0] =

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[0], m[0], _MM_SHUFFLE(0, 0, 0, 0)),
					row0
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[0], m[0], _MM_SHUFFLE(1, 1, 1, 1)),
					row1
				)
			),

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[0], m[0], _MM_SHUFFLE(2, 2, 2, 2)),
					row2
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[0], m[0], _MM_SHUFFLE(3, 3, 3, 3)),
					row3)
			)

		);

	mRes[1] =

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[1], m[1], _MM_SHUFFLE(0, 0, 0, 0)),
					row0
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[1], m[1], _MM_SHUFFLE(1, 1, 1, 1)),
					row1
				)
			),

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[1], m[1], _MM_SHUFFLE(2, 2, 2, 2)),
					row2
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[1], m[1], _MM_SHUFFLE(3, 3, 3, 3)),
					row3)
			)

		);

	mRes[2] =

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[2], m[2], _MM_SHUFFLE(0, 0, 0, 0)),
					row0
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[2], m[2], _MM_SHUFFLE(1, 1, 1, 1)),
					row1
				)
			),

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[2], m[2], _MM_SHUFFLE(2, 2, 2, 2)),
					row2
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[2], m[2], _MM_SHUFFLE(3, 3, 3, 3)),
					row3)
			)

		);

	mRes[3] =

		_mm_add_ps(

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[3], m[3], _MM_SHUFFLE(0, 0, 0, 0)),
					row0
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[3], m[3], _MM_SHUFFLE(1, 1, 1, 1)),
					row1
				)
			),

			_mm_add_ps(

				_mm_mul_ps(
					_mm_shuffle_ps(m[3], m[3], _MM_SHUFFLE(2, 2, 2, 2)),
					row2
				),

				_mm_mul_ps(
					_mm_shuffle_ps(m[3], m[3], _MM_SHUFFLE(3, 3, 3, 3)),
					row3)
			)

		);

}

void invTransposeMatrix128(__m128* m, __m128* result) {

	float mat[9] = {
		_mm_cvtss_f32(m[0]), _mm_cvtss_f32(_mm_shuffle_ps(m[0], m[0], _MM_SHUFFLE(1,1,1,1))), _mm_cvtss_f32(_mm_shuffle_ps(m[0], m[0], _MM_SHUFFLE(2,2,2,2))),
		_mm_cvtss_f32(m[1]), _mm_cvtss_f32(_mm_shuffle_ps(m[1], m[1], _MM_SHUFFLE(1,1,1,1))), _mm_cvtss_f32(_mm_shuffle_ps(m[1], m[1], _MM_SHUFFLE(2,2,2,2))),
		_mm_cvtss_f32(m[2]), _mm_cvtss_f32(_mm_shuffle_ps(m[2], m[2], _MM_SHUFFLE(1,1,1,1))), _mm_cvtss_f32(_mm_shuffle_ps(m[2], m[2], _MM_SHUFFLE(2,2,2,2)))
	};

	// Вычисляем алгебраические дополнения
	float cof[9] = {
		mat[4] * mat[8] - mat[5] * mat[7],  
		mat[5] * mat[6] - mat[3] * mat[8],  
		mat[3] * mat[7] - mat[4] * mat[6],  

		mat[2] * mat[7] - mat[1] * mat[8],  
		mat[0] * mat[8] - mat[2] * mat[6],  
		mat[1] * mat[6] - mat[0] * mat[7], 

		mat[1] * mat[5] - mat[2] * mat[4],  
		mat[2] * mat[3] - mat[0] * mat[5],
		mat[0] * mat[4] - mat[1] * mat[3]  
	};

	// Вычисляем определитель
	float det = mat[0] * cof[0] + mat[1] * cof[1] + mat[2] * cof[2];
	float inv_det = 1.0f / det;

	// Нормализуем и упаковываем обратно в SIMD
	result[0] = _mm_mul_ps(_mm_set_ps(0, cof[2] * inv_det, cof[1] * inv_det, cof[0] * inv_det), _mm_set1_ps(1.0f));
	result[1] = _mm_mul_ps(_mm_set_ps(0, cof[5] * inv_det, cof[4] * inv_det, cof[3] * inv_det), _mm_set1_ps(1.0f));
	result[2] = _mm_mul_ps(_mm_set_ps(0, cof[8] * inv_det, cof[7] * inv_det, cof[6] * inv_det), _mm_set1_ps(1.0f));
	result[3] = _mm_setr_ps(0, 0, 0, 1);
}

float mulVector128Vector128Scalar(__m128 v, __m128 v1) {

	v = _mm_mul_ps(v, v1);

	v1 = _mm_movehl_ps(v, v);

	v = _mm_add_ps(v, v1);

	v1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));

	return  _mm_cvtss_f32(_mm_add_ps(v, v1));

}

__m128 normalizeVector128(__m128 v) {

	__m128 mul = _mm_mul_ps(v, v);

	return _mm_mul_ps(

		v,

		_mm_rsqrt_ps(
			_mm_add_ps(
				_mm_add_ps(

					_mm_shuffle_ps(mul, mul, _MM_SHUFFLE(0, 0, 0, 0)),
					_mm_shuffle_ps(mul, mul, _MM_SHUFFLE(1, 1, 1, 1))

				),

				_mm_shuffle_ps(mul, mul, _MM_SHUFFLE(2, 2, 2, 2))
			)
		)
	);
}

void normalizeVector4f(float* v) {

	float div = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

	v[0] /= div;
	v[1] /= div;
	v[2] /= div;

}

float scalarMulVector4fVector4f_SSE4_1(const float* v, const float* v1) {

	return _mm_cvtss_f32(_mm_dp_ps(_mm_load_ps(v), _mm_load_ps(v1), 0b01110001));

}

float scalarMulVector4fVector4f_NO_SSE4_1(const float* v, const float* v1) {

	return v[0] * v1[0] + v[1] * v1[1] + v[2] * v1[2];

}

float sin(float value) {

	value *= 10.f;
	return sinTable[(int)value];

}

float cos(float value) {

	value *= 10.f;
	return cosTable[(int)value];

}

//-------------------

void mathInit() {

	bool sse4_1 = sse4_1Supported();

	mulVector4fMatrix4f = sse4_1 ? mulVectorMatrix_SSE4_2 : mulVectorMatrix_NoSSE4_2;
	scalarMulVector4fVector4f = sse4_1 ? scalarMulVector4fVector4f_SSE4_1 : scalarMulVector4fVector4f_NO_SSE4_1;

	sinTable = (float*)_mm_malloc(sizeof(float) * TABLE_SIZE, 64);
	cosTable = (float*)_mm_malloc(sizeof(float) * TABLE_SIZE, 64);

	for (float i = 0; i < TABLE_SIZE; i++) {

		sinTable[(int)i] = std::sin(i / 1800.f * PI);
		cosTable[(int)i] = std::cos(i / 1800.f * PI);


	}

}

void mathDestroy() {

	_mm_free(sinTable);
	_mm_free(cosTable);

}

float normalize_angle(float angle) {

	angle = std::fmod(angle, 360.0f);
	return angle < 0.0f ? angle + 360.0f : angle;
}

void normalize_angle_sse(float* angles) {

		__m128 angles128 = _mm_load_ps(angles);
		static const __m128 mod = _mm_set1_ps(360.0f);
		static const __m128 zero = _mm_setzero_ps();

		__m128 remainder = _mm_sub_ps(
			
			angles128, 
			
			_mm_mul_ps(

				_mm_floor_ps(_mm_div_ps(
					angles128,
					mod
				)

				),
				mod
			)
		
		);

		remainder = _mm_add_ps(remainder, _mm_and_ps(_mm_cmplt_ps(remainder, zero), mod));

		_mm_store_ps(angles, remainder);

}

}