#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <thread>
#include<chrono>
#include "Camera.h"
#include "LightSource.h"
#include "DisplayManager.h"
#include "MasterRenderer.h"
#include "OBJLoader.h"
#include "RawModel.h"
#include "Loader.h"
#include "TexturedModel.h"
#include "ModelTexture.h"

int main() {

    DisplayManager myWindow;
    myWindow.createDisplay();

    Loader loader;
    StaticShader shader;
    MasterRenderer renderer(shader);
	OBJLoader objLoader;

	std::vector<Entity>entities;

	float groundVer[] = {
		1,0,0,
		0,0,0,
		0,0,1,
		1,0,1
	};
	float groundTex[] = {
		1,0,
		0,0,
		0,1,
		1,1
	};
	float groundNor[] = {
		0,1,0, 
		0,1,0,
		0,1,0,
		0,1,0
	};
	unsigned int groundInd[] = {
		0,1,3,
		3,1,2
	};
	/*
	RawModel rawGround = loader.loadToVAO(groundVer, 12*sizeof(float), groundTex, 8*sizeof(float), groundNor, 12*sizeof(float), groundInd, 6*sizeof(unsigned int));
	ModelTexture groundDiff = loader.loadTexture("grassy2");
	ModelTexture groundSpec = loader.loadTexture("air");
	TexturedModel groundModel(rawGround, groundDiff, groundSpec, 64);
	for(int x=0; x<64;x++){
		for(int z=0; z<64;z++){
			entities.emplace_back(groundModel, glm::vec3(x, 0, z), 0,0,0,1);
		}
	}

	RawModel rawStall = objLoader.loadObjModel("stall", loader);
	ModelTexture stallDiff = loader.loadTexture("stallTexture");
	ModelTexture stallSpec = loader.loadTexture("stallSpec");
	TexturedModel stallModel(rawStall, stallDiff, stallSpec, 64);
	entities.emplace_back(stallModel, glm::vec3(20,0,32), 0,-90,0,0.66);

	RawModel rawCube = objLoader.loadObjModel("cube", loader);
	ModelTexture boxDiff = loader.loadTexture("container");
	ModelTexture boxSpec = loader.loadTexture("containerSpec");
	TexturedModel boxModel(rawCube, boxDiff, boxSpec, 512);
	entities.emplace_back(boxModel, glm::vec3(28,1,20), 0,0,0,1);
	entities.emplace_back(boxModel, glm::vec3(38,1,32), 0,0,0,1);
	entities.emplace_back(boxModel, glm::vec3(32,1,37), 0,0,0,1);

	RawModel rawLamp = objLoader.loadObjModel("lamp", loader);
	ModelTexture lampDiff = loader.loadTexture("lamp");
	ModelTexture lampSpec = loader.loadTexture("lampSpec");
	TexturedModel lampModel(rawLamp, lampDiff, lampSpec, 128);
	lampModel.getDiffMap().setUseFakeLighting(true);
	entities.emplace_back(lampModel, glm::vec3(24,0,24), 0,0,0,0.5);
	entities.emplace_back(lampModel, glm::vec3(24,0,40), 0,0,0,0.5);
	entities.emplace_back(lampModel, glm::vec3(40,0,24), 0,0,0,0.5);
	entities.emplace_back(lampModel, glm::vec3(40,0,40), 0,0,0,0.5);
	*/

	RawModel hallway_ceiling = objLoader.loadObjModel("ceiling", loader);
	RawModel hallway_floor = objLoader.loadObjModel("floor", loader);
	RawModel hallway_wall = objLoader.loadObjModel("wall", loader);
	RawModel hallway_door = objLoader.loadObjModel("door", loader);
	RawModel hallway_planks = objLoader.loadObjModel("planks", loader);
	ModelTexture ceilingDiff = loader.loadTexture("ceiling");
	ModelTexture floorDiff = loader.loadTexture("floor");
	ModelTexture wallDiff = loader.loadTexture("rock");
	ModelTexture doorDiff = loader.loadTexture("door");
	ModelTexture planksDiff = loader.loadTexture("planks");
	ModelTexture ceilingSpec = loader.loadTexture("air");
	ModelTexture floorSpec = loader.loadTexture("air");
	ModelTexture wallSpec = loader.loadTexture("air");
	ModelTexture doorSpec = loader.loadTexture("air");
	ModelTexture planksSpec = loader.loadTexture("air");
	ModelTexture ceilingNormal = loader.loadTexture("ceilingNormal");
	ModelTexture floorNormal = loader.loadTexture("floorNormal");
	ModelTexture wallNormal = loader.loadTexture("rockNormal");
	ModelTexture doorNormal = loader.loadTexture("doorNormal");
	ModelTexture planksNormal = loader.loadTexture("planksNormal");
	TexturedModel hallway_ceilingModel(hallway_ceiling, ceilingDiff, ceilingSpec, ceilingNormal, 64);
	TexturedModel hallway_floorModel(hallway_floor, floorDiff, floorSpec, floorNormal, 64);
	TexturedModel hallway_wallModel(hallway_wall, wallDiff, wallSpec, wallNormal, 64);
	TexturedModel hallway_doorModel(hallway_door, doorDiff, doorSpec, doorNormal, 64);
	TexturedModel hallway_planksModel(hallway_planks, planksDiff, planksSpec, planksNormal, 64);
	entities.emplace_back(hallway_ceilingModel, glm::vec3(0,0,0), 0,0,0,0.03);
	entities.emplace_back(hallway_floorModel, glm::vec3(0,0,0), 0,0,0,0.03);
	entities.emplace_back(hallway_wallModel, glm::vec3(0,0,0), 0,0,0,0.03);
	entities.emplace_back(hallway_doorModel, glm::vec3(0,0,0), 0,0,0,0.03);
	entities.emplace_back(hallway_planksModel, glm::vec3(0,0,0), 0,0,0,0.03);

	Camera camera(myWindow.getWindow(), myWindow);

    for(Entity& entity : entities) {

		renderer.processEntity(entity);
	}

	double last = glfwGetTime();

    while(!myWindow.shouldClose()) {
		double current = glfwGetTime();

		if(current - last >= 1.0/60.0) {
			last = current;
			
            camera.move();

			renderer.render(camera);

			myWindow.updateDisplay();
		}
    }

    shader.cleanUp();
	loader.cleanUp();
    myWindow.closeDisplay();
}