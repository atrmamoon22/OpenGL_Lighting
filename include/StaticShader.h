#pragma once
#include "ShaderProgram.h"
#include "Camera.h"
#include "Maths.h"
#include "LightSource.h"
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class StaticShader : public ShaderProgram {

    public:

        StaticShader();

        void loadTransformationMatrix(glm::mat4 matrix);
        void loadProjectionMatrix(glm::mat4 projection);
        void loadViewMatrix(Camera& camera);

        void loadDirLight(glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);
        void loadPointLight(int index, glm::vec3 position, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float con, float lin, float quad);
        void loadSpotLight(glm::vec3 position, glm::vec3 direction, float cutoff, float outCutoff, float con, float lin, float quad, 
            glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);
        void loadMaterial();
        void loadShininess(float shininess);

        void loadViewPos(Camera& camera);
        void loadSkyColour(float r, float g, float b);


        void getAllUniformLocations() override;
        
    private:

        int location_transformationMatrix;
        int location_projectionMatrix;
        int location_viewMatrix;

        int location_skyColour;

        int location_viewPos;

        int location_dirLight_direction;
        int location_dirLight_ambient;
        int location_dirLight_diffuse;
        int location_dirLight_specular;

        int location_pointLight_position[4];
        int location_pointLight_ambient[4];
        int location_pointLight_diffuse[4];
        int location_pointLight_specular[4];
        int location_pointLight_con[4];
        int location_pointLight_lin[4];
        int location_pointLight_quad[4];

        int location_spotLight_position;
        int location_spotLight_direcion;
        int location_spotLight_ambient;
        int location_spotLight_diffuse;
        int location_spotLight_specular;
        int location_spotLight_cutoff;
        int location_spotLight_outCutoff;
        int location_spotLight_con;
        int location_spotLight_lin;
        int location_spotLight_quad;

        int location_material_diffMap;
        int location_material_specMap;
        int location_material_normalMap;
        int location_material_shininess;

        Maths maths;
};