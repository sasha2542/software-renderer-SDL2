#ifndef SCENE_H
#define SCENE_H
#include "obj_model.h"
#include "camera.h"
#include <iostream>

namespace GL {

	struct OBJ_Model;

	struct Scene {

		OBJ_Model** models;
		int modelsCount, modelsArrReserv;
		//Light* light;

	};

	//void extern OBJ_ModelRender(OBJ_Model* model, Scene* scene, Camera* camera, float* modelMatrix);

	Scene* sceneCreate();
	void sceneDestroy(Scene* scene);
	void sceneRender(Scene* scene, Camera* camera);
	void scenePushModel(Scene* scene, OBJ_Model* model);

}
 
#endif