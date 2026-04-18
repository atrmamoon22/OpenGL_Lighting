#include "MasterRenderer.h"

MasterRenderer::MasterRenderer(StaticShader& shader) :shader(shader), renderer(shader){
}

void MasterRenderer::render(Camera& camera) {

    renderer.prepare();
    shader.start();
    shader.loadViewMatrix(camera);
    shader.loadViewPos(camera);
    shader.loadSpotLight(camera.getPosition()-glm::vec3(0,0.6,0), camera.getDirection(), glm::cos(glm::radians(22.5f)), glm::cos(glm::radians(27.5f)), 
        1.0, 0.03, 0.002, glm::vec3(0.0,0.0,0.0), glm::vec3(1.0,1.0,1.0), glm::vec3(1.0,1.0,1.0));

    renderer.render(entities);
    shader.stop();
    //entities.clear();
}

void MasterRenderer::processEntity(Entity& entity) {

    TexturedModel* entityModel = &entity.getModel();
    entities[entityModel].push_back(&entity);
}