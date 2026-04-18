#include "Renderer.h"

Renderer::Renderer(StaticShader& shader) :shader(shader){

    enableCulling();

    glm::vec3 pointLightPositions[] = {
        glm::vec3( 0.0f,  1.5f,  0.0f),
        glm::vec3( 0.0f, 1.5f, 10.0f),
        glm::vec3(0.0f,  1.5f, -10.0f),
        glm::vec3( 0.0f,  1.5f, -17.0f)
    };
    glm::vec3 pointLightDiffuse[] = {
        glm::vec3( 0.0),
        glm::vec3( 1.0f, 1.0f, 1.0f),
        glm::vec3(0),
        glm::vec3(0)
    };
    glm::vec3 pointLightSpecular[] = {
        glm::vec3(0),
        glm::vec3( 1.0f,  1.0f, 1.0f),
        glm::vec3(0),
        glm::vec3(0)
    };

    createProjectionMatrix();
    shader.start();
    shader.loadProjectionMatrix(projectionMatrix);
    shader.loadSkyColour(0.5f, 0.7f, 1.0f);
    shader.loadDirLight(glm::vec3(-0.2f, -1.0f, -0.3f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.3f, 0.3f, 0.3f));
    for(int i=0; i<4; i++){
        shader.loadPointLight(i, pointLightPositions[i], glm::vec3(0.0f, 0.0f, 0.0f), pointLightDiffuse[i], pointLightSpecular[i],
    1.0, 0.09, 0.032);
    }
    shader.loadMaterial();
    shader.stop();
}

void Renderer::prepare() {
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
}

void Renderer::render(std::unordered_map<TexturedModel*, std::vector<Entity*>>& entities) {

    for(const auto& pair : entities) {
        TexturedModel* model = pair.first;
        prepareTexturedModel(*model);
        const std::vector<Entity*>& batch = pair.second;
        for(Entity* entity : batch) {
            prepareInstance(*entity);
            glDrawElements(GL_TRIANGLES, model->getRawModel().getvertexCount(), GL_UNSIGNED_INT, 0);
        }
        unbindTexturedModel();
    }
}

void Renderer::prepareTexturedModel(TexturedModel& model) {
    RawModel rawModel = model.getRawModel();
    glBindVertexArray(rawModel.getVAOId());
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);

    ModelTexture diff = model.getDiffMap();

    shader.loadShininess(model.getShininess());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, diff.getID());

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, model.getSpecMap().getID());

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, model.getNormalMap().getID());

}

void Renderer::prepareInstance(Entity& entity) {
    glm::mat4 transformationMatrix = maths.createTransformationMatrix(entity.getPosition(), entity.getRotX(), entity.getRotY(), entity.getRotZ(), entity.getScale());
    shader.loadTransformationMatrix(transformationMatrix);
}

void Renderer::unbindTexturedModel() {
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glDisableVertexAttribArray(2);
    glEnableVertexAttribArray(3);
    glBindVertexArray(0);
}

void Renderer::enableCulling(){
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}
void Renderer::disableCulling(){
    glDisable(GL_CULL_FACE);
}

void Renderer::createProjectionMatrix() {
    float fov = glm::radians(FOV);
    float aspectRatio = (float) display.getWidth() / (float) display.getHeight();
    projectionMatrix = glm::perspective(fov, aspectRatio, NEAR_PLANE, FAR_PLANE);
}