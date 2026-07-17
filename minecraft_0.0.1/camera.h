#ifndef CAMERA_H
#define CAMERA_H
#include "screen.h"
#include "gl_math_.h"

namespace GL {

	struct Camera {

		GL::Screen* screen;

		__m128
			look,
			side,
			up,
			coords;

		float* angle;

		__m128
			* viewMatrix,
			* projectionMatrix,
			* viewProjectionMatrix;

		float fov, nearZ, farZ, aspect;
		bool
			reCalculateViewMatrix,
			reCalculateProjectionMatrix,
			reCalculateViewProjectionMatrix;

	};

	Camera* cameraCreate(GL::Screen* screen, __m128 position, __m128 cameraAngles, float fov, float nearZ, float farZ);

	void cameraDestroy(Camera* camera);

	void cameraSetPos(Camera* camera, __m128 position);

	void cameraMove(Camera* camera, float x, float y, float z);

	void cameraRotation(Camera* camera, float x, float y, float z = 0);

	void cameraSetFov(Camera* camera, float fov);

	void cameraSetFarZ(Camera* camera, float farZ);

	__m128* cameraGetviewMatrix(Camera* camera);

	__m128* cameraGetProjectionMatrix(Camera* camera);

	__m128* cameraGetViewProjectionMatrix(Camera* camera);

	void cameraSetNearZ(Camera* camera, float nearZ);

}

#endif