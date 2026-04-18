#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "DisplayManager.h"
#include "Entity.h"
#include "TexturedModel.h"
#include "RawModel.h"

class Camera{

    public:

        Camera(GLFWwindow* window, DisplayManager& display);

        void move();

        glm::vec3 getPosition();
        glm::vec3 getDirection();
        float getPitch();
        float getYaw();
    
    private:

        float speed;
        float currentVertSpeed = 0;
        float gravity;
        bool isInAir = false;
        int initial_height = 0;
        int final_height = 0;

        DisplayManager& display;

        double lastMouseX = 0;
        double lastMouseY = 0;
        float sensitivity = 0.15f;

        GLFWwindow* window;
        glm::vec3 position;
        float pitch=0;
        float yaw=0;
};