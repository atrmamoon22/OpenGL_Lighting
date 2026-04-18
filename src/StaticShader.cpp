#include "StaticShader.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

StaticShader::StaticShader() 
    : ShaderProgram("res/VertexShader.txt", "res/FragmentShader.txt") {
        ShaderProgram::start();
        getAllUniformLocations();
        ShaderProgram::stop();
    };


void StaticShader::getAllUniformLocations() {

    location_transformationMatrix = getUniformLocation("transformationMatrix");
    location_projectionMatrix = getUniformLocation("projectionMatrix");
    location_viewMatrix = getUniformLocation("viewMatrix");

    location_viewPos = getUniformLocation("viewPos");
    location_skyColour = getUniformLocation("skyColour");

    location_dirLight_direction = getUniformLocation("dirLight.direction");
    location_dirLight_ambient = getUniformLocation("dirLight.ambient");
    location_dirLight_diffuse = getUniformLocation("dirLight.diffuse");
    location_dirLight_specular = getUniformLocation("dirLight.specular");

    for (int i = 0; i < 4; i++) {
    std::string idx = std::to_string(i);
    location_pointLight_position[i]  = getUniformLocation(("pointLights[" + idx + "].position").c_str());
    location_pointLight_ambient[i]   = getUniformLocation(("pointLights[" + idx + "].ambient").c_str());
    location_pointLight_diffuse[i]   = getUniformLocation(("pointLights[" + idx + "].diffuse").c_str());
    location_pointLight_specular[i]  = getUniformLocation(("pointLights[" + idx + "].specular").c_str());
    location_pointLight_con[i]  = getUniformLocation(("pointLights[" + idx + "].constant").c_str());
    location_pointLight_lin[i]    = getUniformLocation(("pointLights[" + idx + "].linear").c_str());
    location_pointLight_quad[i] = getUniformLocation(("pointLights[" + idx + "].quadratic").c_str());
    }

    location_spotLight_position = getUniformLocation("spotLight.position");
    location_spotLight_direcion = getUniformLocation("spotLight.direction");
    location_spotLight_ambient = getUniformLocation("spotLight.ambient");
    location_spotLight_diffuse = getUniformLocation("spotLight.diffuse");
    location_spotLight_specular = getUniformLocation("spotLight.specular");
    location_spotLight_cutoff = getUniformLocation("spotLight.cutOff");
    location_spotLight_outCutoff = getUniformLocation("spotLight.outerCutOff");
    location_spotLight_con = getUniformLocation("spotLight.constant");
    location_spotLight_lin = getUniformLocation("spotLight.linear");
    location_spotLight_quad = getUniformLocation("spotLight.quadratic");

    location_material_diffMap = getUniformLocation("material.diffuse");
    location_material_specMap = getUniformLocation("material.specular");
    location_material_normalMap = getUniformLocation("material.normal");
    location_material_shininess = getUniformLocation("material.shininess");
}

void StaticShader::loadSkyColour(float r, float g, float b) {
    
    ShaderProgram::loadVector(location_skyColour, glm::vec3(r,g,b));
}

void StaticShader::loadTransformationMatrix(glm::mat4 matrix) {
    
    ShaderProgram::loadMatrix(location_transformationMatrix, matrix);
}

void StaticShader::loadDirLight(glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular){
    ShaderProgram::loadVector(location_dirLight_direction, direction);
    ShaderProgram::loadVector(location_dirLight_ambient, ambient);
    ShaderProgram::loadVector(location_dirLight_diffuse, diffuse);
    ShaderProgram::loadVector(location_dirLight_specular, specular);
}

void StaticShader::loadPointLight(int index, glm::vec3 position, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular,
    float con, float lin, float quad) {
    ShaderProgram::loadVector(location_pointLight_position[index], position);
    ShaderProgram::loadVector(location_pointLight_ambient[index], ambient);
    ShaderProgram::loadVector(location_pointLight_diffuse[index], diffuse);
    ShaderProgram::loadVector(location_pointLight_specular[index], specular);
    ShaderProgram::loadFloat(location_pointLight_con[index], con);
    ShaderProgram::loadFloat(location_pointLight_lin[index], lin);
    ShaderProgram::loadFloat(location_pointLight_quad[index], quad);
}

void StaticShader::loadSpotLight(glm::vec3 position, glm::vec3 direction, float cutoff, float outCutoff, float con, float lin, float quad, 
    glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular) {
    ShaderProgram::loadVector(location_spotLight_position, position);
    ShaderProgram::loadVector(location_spotLight_direcion, direction);
    ShaderProgram::loadVector(location_spotLight_ambient, ambient);
    ShaderProgram::loadVector(location_spotLight_diffuse, diffuse);
    ShaderProgram::loadVector(location_spotLight_specular, specular);
    ShaderProgram::loadFloat(location_spotLight_cutoff, cutoff);
    ShaderProgram::loadFloat(location_spotLight_outCutoff, outCutoff);
    ShaderProgram::loadFloat(location_spotLight_con, con);
    ShaderProgram::loadFloat(location_spotLight_lin, lin);
    ShaderProgram::loadFloat(location_spotLight_quad, quad);
}

void StaticShader::loadMaterial() {
    ShaderProgram::loadInt(location_material_diffMap, 0);
    ShaderProgram::loadInt(location_material_specMap, 1);
    ShaderProgram::loadInt(location_material_normalMap, 2);
}
void StaticShader::loadShininess(float shininess){
    ShaderProgram::loadFloat(location_material_shininess, shininess);
}

void StaticShader::loadViewPos(Camera& camera){
    ShaderProgram::loadVector(location_viewPos, camera.getPosition());
}

void StaticShader::loadViewMatrix(Camera& camera) {
    glm::mat4 viewMatrix = maths.createViewMatrix(camera);
    
    ShaderProgram::loadMatrix(location_viewMatrix, viewMatrix);
}

void StaticShader::loadProjectionMatrix(glm::mat4 projection) {

    ShaderProgram::loadMatrix(location_projectionMatrix, projection);
}