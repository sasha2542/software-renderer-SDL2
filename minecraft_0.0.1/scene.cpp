#include "scene.h"


namespace GL{

	Scene* sceneCreate() {

		Scene* scene = new Scene;
		(*scene).modelsCount = 0;
		(*scene).modelsArrReserv = 0;
		return scene;

	}

	void scenePushModel(Scene* scene, OBJ_Model* model) {

		OBJ_Model** models = (*scene).models;
		int modelsCount = (*scene).modelsCount;

		if (!(*scene).modelsArrReserv) {

			int reserv = (modelsCount + 10) * 2;


			OBJ_Model** buff = (OBJ_Model**)_mm_malloc(sizeof(OBJ_Model*) * reserv, 16);
			std::memcpy(buff, models, (*scene).modelsCount * sizeof(OBJ_Model*));
			(*scene).modelsArrReserv = reserv;
			(*scene).models = buff;

			if (modelsCount) {

				_mm_free(models);

			}
			models = buff;

		}

		models[modelsCount] = model;
		++(*scene).modelsCount;
		--(*scene).modelsArrReserv;

	}

	void sceneDestroy(Scene* scene) {

		int modelsCount = (*scene).modelsCount;
		OBJ_Model** models = (*scene).models;

		for (int i = 0; i < modelsCount; i++) {

			delete models[i];

		}

		_mm_free(models);

	}

	void sceneRender(Scene* scene, GL::Camera* camera) {

		

	}

}