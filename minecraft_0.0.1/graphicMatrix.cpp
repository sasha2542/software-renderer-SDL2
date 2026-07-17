#include "graphicMatrix.h"

namespace GL_MATH {

	void rotationXYZMatrixUpdate(float* m, float x, float y, float z) {

		float
			cx = GL_MATH::cos(x),
			cy = GL_MATH::cos(y),
			cz = GL_MATH::cos(z),
			sx = GL_MATH::sin(x),
			sy = GL_MATH::sin(y),
			sz = GL_MATH::sin(z);

		const float 
			sysx = sy * sx,
			sycx = sy * cx,
			cysz = cy * sz,
			cycz = cy * cz;

		_mm_store_ps(m,
			_mm_set_ps(0.0f,				 // w
				cz * sycx + sz * sx,		 // z
				cz * sysx - sz * cx,		 // y
				cycz));						 // x

		_mm_store_ps(m + 4,
			_mm_set_ps(0.0f,              
				sz * sycx - cz * sx,  
				sz * sysx + cz * cx,  
				cysz));           

		_mm_store_ps(m + 8,
			_mm_set_ps(0.0f,             
				cy * cx,            
				cy * sx,           
				-sy));           

		_mm_store_ps(m + 12,
			_mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f));

	}

	void rotationXYZMatrix128Update(__m128* m, float x, float y, float z) {

		float
			cx = GL_MATH::cos(x),
			cy = GL_MATH::cos(y),
			cz = GL_MATH::cos(z),
			sx = GL_MATH::sin(x),
			sy = GL_MATH::sin(y),
			sz = GL_MATH::sin(z);

		const float
			sysx = sy * sx,
			sycx = sy * cx,
			cysz = cy * sz,
			cycz = cy * cz;

		m[0] =
			_mm_set_ps(0.0f,				 // w
				cz * sycx + sz * sx,		 // z
				cz * sysx - sz * cx,		 // y
				cycz);				 // x

		m[1] =
			_mm_set_ps(0.0f,
				sz * sycx - cz * sx,
				sz * sysx + cz * cx,
				cysz);

		m[2] =
			_mm_set_ps(0.0f,
				cy * cx,
				cy * sx,
				-sy);

		m[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);


	}

	void moveMatrixUpdate(float* m, float x, float y, float z) {

		static const __m128 r0 = _mm_setr_ps(1.f, 0.f, 0.f, 0.f);
		static const __m128 r1 = _mm_setr_ps(0.f, 1.f, 0.f, 0.f);
		static const __m128 r2 = _mm_setr_ps(0.f, 0.f, 1.f, 0.f);

		_mm_store_ps(m, r0);
		_mm_store_ps(m + 4, r1);
		_mm_store_ps(m + 8, r2);
		_mm_store_ps(m + 12, _mm_setr_ps(x, y, z, 1));

	}

	void moveMatrix128Update(__m128* m, __m128 coords) {

		static const __m128 r0 = _mm_setr_ps(1.f, 0.f, 0.f, 0.f);
		static const __m128 r1 = _mm_setr_ps(0.f, 1.f, 0.f, 0.f);
		static const __m128 r2 = _mm_setr_ps(0.f, 0.f, 1.f, 0.f);

		m[0] = r0;
		m[1] = r1;
		m[2] = r2;
		m[3] = coords;

	}

	void scaleMatrixUpdate(float* m, float scale) {

		_mm_store_ps(m, _mm_set_ps(0.0f, 0.0f, 0.0f, scale));

		_mm_store_ps(m + 4, _mm_set_ps(0.0f, 0.0f, scale, 0.0f));

		_mm_store_ps(m + 8, _mm_set_ps(0.0f, scale, 0.0f, 0.0f));

		_mm_store_ps(m + 12, _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f));

	}

	void scaleMatrix128Update(__m128* m, float scale) {

		m[0] = _mm_set_ps(0.0f, 0.0f, 0.0f, scale);

		m[1] = _mm_set_ps(0.0f, 0.0f, scale, 0.0f);

		m[2] = _mm_set_ps(0.0f, scale, 0.0f, 0.0f);

		m[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);

	}

	void rotationXYMatrixUpdate(float* m, float x, float y) {

		float
			cx = GL_MATH::cos(x),
			cy = GL_MATH::cos(y),
			sx = GL_MATH::sin(x),
			sy = GL_MATH::sin(y);

		_mm_store_ps(m, _mm_setr_ps(cy, 0.f, -sy, 0.f));

		_mm_store_ps(m + 4, _mm_setr_ps(sx * sy, cx, sx* cy, 0.f));

		_mm_store_ps(m + 8, _mm_setr_ps(cx * sy, -sx, cx * cy , 0.f));

		_mm_store_ps(m + 12, _mm_setr_ps(0.f, 0.f, 0.f, 1.f));

	}

	void rotationXYMatrix128Update(__m128* m, float x, float y) {

		float
			cx = GL_MATH::cos(x),
			cy = GL_MATH::cos(y),
			sx = GL_MATH::sin(x),
			sy = GL_MATH::sin(y);

		m[0] = _mm_setr_ps(cy, 0.f, -sy, 0.f);

		m[1] = _mm_setr_ps(sx * sy, cx, sx * cy, 0.f);

		m[2] = _mm_setr_ps(cx * sy, -sx, cx * cy, 0.f);

		m[3] = _mm_setr_ps(0.f, 0.f, 0.f, 1.f);

	}

	// проекционная матрица, которая нормирует координаты по Х c учетом угла обзора (по У уже нормированы, так как окно принято высотой 1 и шириной х). 
	// так как высота и ширина окна равны 2, - значит отношение зет ближнего к стороне экрана ( 1 ) даст возможность его вычислить. так как сторона ровна 1, 
	// то зет ближнее будет равно 1/tg(a/2). a/2 - так как считаем для стороны равной 1, то есть пололвине экрана.
	// z - координата проецируется на отрезок (-1, 1) для теста глубины и сохраняется истинное значения в компоненту w для последнего этапа процирования ( деление на зет координату)

	void projectionMatrixUpdate(float* m, float aspect,float fov, float nearZ, float farZ) {

		//убрал near_z из знаменятеля.

		float
			scaleY = 1.f / std::tan(fov / 2 * 3.14159f / 180.f),
			scaleX = scaleY / aspect;

		_mm_store_ps(m, _mm_setr_ps(scaleX, 0.f, 0.f, 0.f));
		_mm_store_ps(m + 4, _mm_setr_ps(0.f, scaleY, 0.f, 0.f));
		_mm_store_ps(m + 8, _mm_setr_ps(0.f, 0.f, 2 / (farZ - nearZ), 1.f));
		_mm_store_ps(m + 12, _mm_setr_ps(0.f, 0.f, 1 - 2 * farZ / (farZ - nearZ), 0.f));

	}

	void projectionMatrix128Update(__m128* m, float aspect, float fov, float nearZ, float farZ) {

		float
			scaleY = 1.f / std::tan(fov / 2 * 3.14159f / 180.f),
			scaleX = scaleY / aspect;

		m[0] = _mm_setr_ps(scaleX, 0.f, 0.f, 0.f);
		m[1] = _mm_setr_ps(0.f, scaleY, 0.f, 0.f);
		m[2] = _mm_setr_ps(0.f, 0.f, 2 / (farZ - nearZ), 1.f);
		m[3] = _mm_setr_ps(0.f, 0.f, 1 - 2 * farZ / (farZ - nearZ), 0.f);

	}
	 

	void viewMatrixUpdate(float* m, float* coords, float* angle) {

		float
			cx = GL_MATH::cos(angle[0]),
			sx = -GL_MATH::sin(angle[0]),
			cy = GL_MATH::cos(angle[1]),
			sy = -GL_MATH::sin(angle[1]);

		m[0] = cy;
		m[1] = sx * sy;
		m[2] = -sy * cx;
		m[3] = 0;
		m[4] = 0;
		m[5] = cx;
		m[6] = sx;
		m[7] = 0;
		m[8] = sy;
		m[9] = sx * -cy;
		m[10] = cx * cy;
		m[11] = 0;
		m[12] = -coords[0] * cy + sy * -coords[2];
		m[13] = sx * sy * -coords[0] + cx * -coords[1] - sx * cy * -coords[2];
		m[14] = sy * cx * coords[0] - sx * coords[1] - cx * cy * coords[2];
		m[15] = 1.f;

	}

	void viewMatrix128Update(__m128* m, __m128 coords, float* angle) {

		alignas(16) float coordsf[4];
		_mm_store_ps(coordsf, coords);

		float
			cx = GL_MATH::cos(angle[0]),
			sx = -GL_MATH::sin(angle[0]),
			cy = GL_MATH::cos(angle[1]),
			sy = -GL_MATH::sin(angle[1]);


		m[0] = _mm_setr_ps(cy, sx * sy, -sy * cx, 0.f);
		m[1] = _mm_setr_ps(0.f, cx, sx, 0.f );
		m[2] = _mm_setr_ps(sy, sx * -cy, cx * cy, 0.f);
		m[3] = _mm_setr_ps(
		
			-coordsf[0] * cy + sy * -coordsf[2],
			sx* sy * -coordsf[0] + cx * -coordsf[1] - sx * cy * -coordsf[2],
			sy* cx* coordsf[0] - sx * coordsf[1] - cx * cy * coordsf[2],
			1.f
		
		);
	}

	void modelMatrixUpdate(float* m, float* coords, float* angles) {


		float
			cx = GL_MATH::cos(angles[0]),
			cy = GL_MATH::cos(angles[1]),
			cz = GL_MATH::cos(angles[2]),
			sx = GL_MATH::sin(angles[0]),
			sy = GL_MATH::sin(angles[1]),
			sz = GL_MATH::sin(angles[2]);

		const float
			sysx = sy * sx,
			sycx = sy * cx,
			cysz = cy * sz,
			cycz = cy * cz;

		_mm_store_ps(m,
			_mm_set_ps(
				0.0f,				 // w
				cz * sycx + sz * sx,		 // z
				cz * sysx - sz * cx,		 // y
				cycz
			));						 // x

		_mm_store_ps(m + 4,
			_mm_set_ps(
				0.0f,
				sz * sycx - cz * sx,
				sz * sysx + cz * cx,
				cysz
			));

		_mm_store_ps(m + 8,
			_mm_set_ps(
				0.0f,
				cy * cx,
				cy * sx,
				-sy
			));

		_mm_store_ps(m + 12, _mm_load_ps(coords));



	}

	void modelMatrix128Update(__m128* m, __m128 coords, float* angles, float scale) {


		float
			cx = GL_MATH::cos(angles[0]),
			cy = GL_MATH::cos(angles[1]),
			cz = GL_MATH::cos(angles[2]),
			sx = GL_MATH::sin(angles[0]),
			sy = GL_MATH::sin(angles[1]),
			sz = GL_MATH::sin(angles[2]);

		__m128 scale128 = _mm_load1_ps(&scale);

		const float
			sysx = sy * sx,
			sycx = sy * cx,
			cysz = cy * sz,
			cycz = cy * cz;

		m[0] =
			_mm_mul_ps(
				_mm_set_ps(
					0.0f,				 // w
					(cz * sycx + sz * sx),		 // z
					(cz * sysx - sz * cx),		 // y
					cycz
				),
				scale128
			);

		m[1] =
			_mm_mul_ps(
				_mm_set_ps(
					0.0f,
					(sz * sycx - cz * sx),
					(sz * sysx + cz * cx),
					cysz
				),
				scale128
			);

		m[2] =
			_mm_mul_ps(
				_mm_set_ps(
					0.0f,
					cy * cx,
					cy * sx,
					-sy
				),
				scale128
			);

		m[3] = coords;



	}

}