#include "camera.h"

namespace GL {

	Camera* cameraCreate(GL::Screen* screen, __m128 coords, __m128 angles, float fov, float nearZ, float farZ) {

		Camera* camera = (Camera*) _mm_malloc(sizeof(Camera), 64);// new Camera;
		(*camera).screen = screen;
		(*camera).coords = coords;
		(*camera).look = _mm_setr_ps(0.f,0.f,1.f,0.f);
		(*camera).side = _mm_setr_ps(1.f,0.f,0.f,0.f);
		(*camera).up = _mm_setr_ps(0.f, -1.f, 0.f, 0.f);
		(*camera).angle = (float*)_mm_malloc(sizeof(float) * 4, 16);
		(*camera).viewMatrix = (__m128*) _mm_malloc(sizeof(__m128) * 4, 16);
		(*camera).projectionMatrix = (__m128*) _mm_malloc(sizeof(__m128) * 4, 16);
		(*camera).viewProjectionMatrix = (__m128*) _mm_malloc(sizeof(__m128) * 4, 16);
		(*camera).aspect = (*screen).width / (*screen).height;
		(*camera).farZ = farZ;
		(*camera).nearZ = nearZ;
		(*camera).fov = fov;
		(*camera).reCalculateProjectionMatrix = 1;
		(*camera).reCalculateViewMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;

		_mm_store_ps((*camera).angle, angles);
		cameraGetViewProjectionMatrix(camera);

		return camera;

	}

	void cameraDestroy(Camera* camera) {

		//_mm_free((*camera).coords);
		_mm_free((*camera).angle);
		_mm_free((*camera).viewMatrix);
		_mm_free((*camera).projectionMatrix);
		_mm_free((*camera).viewProjectionMatrix);
		_mm_free(camera);


	}

	void cameraSetPos(Camera* camera, __m128 position) {

		(*camera).coords = _mm_add_ps((*camera).coords, position);
		(*camera).reCalculateViewMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;

	}

	void cameraMove(Camera* camera, float x, float y, float z) {

		
		if (x) {

			(*camera).coords = _mm_add_ps((*camera).coords, _mm_mul_ps((*camera).side, _mm_load1_ps(&x)));

		}

		if (z) {

			(*camera).coords = _mm_add_ps((*camera).coords, _mm_mul_ps((*camera).look, _mm_load1_ps(&z)));

		}

		if (y) {

			(*camera).coords = _mm_add_ps((*camera).coords, _mm_mul_ps((*camera).up, _mm_set1_ps(-y)));

		}

		(*camera).reCalculateViewMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;
	}

	void cameraRotation(Camera* camera, float x, float y, float z) {

		 

		float angle_x = (*camera).angle[0] + x;

		//std::cout << angle_x << std::endl;

		//if (angle_x < 90 && angle_x > 270) {

			(*camera).angle[0] = angle_x;

		//}

		(*camera).angle[1] += y;
		 

		(*camera).reCalculateViewMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;


	}

	void cameraSetFov(Camera* camera, float fov) {

		(*camera).fov = fov;
		(*camera).reCalculateProjectionMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;

	}

	void cameraSetFarZ(Camera* camera, float farZ) {

		(*camera).farZ = farZ;
		(*camera).reCalculateProjectionMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;
	}

	void cameraSetNearZ(Camera* camera, float nearZ) {

		(*camera).nearZ = nearZ;
		(*camera).reCalculateProjectionMatrix = 1;
		(*camera).reCalculateViewProjectionMatrix = 1;
	}

	__m128* cameraGetviewMatrix(Camera* camera) {

		if ((*camera).reCalculateViewMatrix) {

			(*camera).reCalculateViewMatrix = 0;

			GL_MATH::normalize_angle_sse((*camera).angle);

			float* angle = (*camera).angle;
			alignas(16) float coords[4];
			_mm_store_ps(coords, (*camera).coords);

			__m128
				* m = (*camera).viewMatrix;

			float
				cx = GL_MATH::cos(angle[0]),
				sx = -GL_MATH::sin(angle[0]),
				cy = GL_MATH::cos(angle[1]),
				sy = -GL_MATH::sin(angle[1]);

			(*camera).look = _mm_setr_ps(-sy, 0.f, cy, 0.f);

			(*camera).side = _mm_setr_ps(cy, 0, sy, 0.f);

			m[0] = _mm_setr_ps(cy, sx * sy, -sy * cx, 0.f);
			
			m[1] = _mm_setr_ps(0.f, cx, sx, 0.f);

			m[2] = _mm_setr_ps(sy, sx * -cy, cx * cy, 0.f);

			m[3] = _mm_setr_ps(

						-coords[0] * cy + sy * -coords[2],
						sx * sy * -coords[0] + cx * -coords[1] - sx * cy * -coords[2],
						sy * cx * coords[0] - sx * coords[1] - cx * cy * coords[2],
						1.f
				);

		}

		return (*camera).viewMatrix;

	}

	__m128* cameraGetProjectionMatrix(Camera* camera) {

		if ((*camera).reCalculateProjectionMatrix) {

			(*camera).reCalculateProjectionMatrix = 0;

			GL_MATH::projectionMatrix128Update((*camera).projectionMatrix, (*camera).aspect, (*camera).fov, (*camera).nearZ, (*camera).farZ);

		}

		return (*camera).projectionMatrix;

	}

	__m128* cameraGetViewProjectionMatrix(Camera* camera) {

		if ((*camera).reCalculateViewProjectionMatrix) {

			(*camera).reCalculateViewProjectionMatrix = 0;

			GL_MATH::mulMatrix128Matrix128(
				cameraGetviewMatrix(camera),
				cameraGetProjectionMatrix(camera),
				(*camera).viewProjectionMatrix
			);

		}

		return (*camera).viewProjectionMatrix;

	}

}