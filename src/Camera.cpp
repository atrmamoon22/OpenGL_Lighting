#include "Camera.h"

Camera::Camera(GLFWwindow* window, DisplayManager& display)
    :display(display) {
    
    this->window = window;
    this->speed = 5.5;
    this->gravity = -0.8;
    this->position = glm::vec3(0,1.5,16);

    double mouseX;
    double mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);

    double dx = mouseX - lastMouseX;
    double dy = lastMouseY - mouseY;

    lastMouseX = mouseX;
    lastMouseY = mouseY;
}

void Camera::move(){

    float yawRad = (float) glm::radians(yaw);
 
    float forwardX = (float) glm::sin(yawRad);
    float forwardZ = (float) -glm::cos(yawRad);
    float rightX = (float) glm::sin(yawRad + glm::half_pi<float>());
    float rightZ = (float) -glm::cos(yawRad + glm::half_pi<float>());

    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        position.x += forwardX*speed*display.getFrameTime();
        position.z += forwardZ*speed*display.getFrameTime();
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        position.x -= forwardX*speed*display.getFrameTime();
        position.z -= forwardZ*speed*display.getFrameTime();
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        position.x += rightX*speed*display.getFrameTime();
        position.z += rightZ*speed*display.getFrameTime();
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        position.x -= rightX*speed*display.getFrameTime();
        position.z -= rightZ*speed*display.getFrameTime();
    }
    if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        position.y += speed*display.getFrameTime();
    }
    if(glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        position.y -= speed*display.getFrameTime();
    }

    double mouseX;
    double mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);

    double dx = mouseX - lastMouseX;
    double dy = lastMouseY - mouseY;

    lastMouseX = mouseX;
    lastMouseY = mouseY;

    yaw += dx * sensitivity;
    pitch -= dy * sensitivity;

    if (pitch > 90) {
        pitch = 90;
    }
    if (pitch < -90) {
        pitch = -90;
    }
}

glm::vec3 Camera::getPosition() {
    return position;
}

glm::vec3 Camera::getDirection(){
    glm::vec3 direction;
    direction.x = cos(glm::radians(-pitch))*sin(glm::radians(yaw));
    direction.y = sin(glm::radians(-pitch))-0.2;
    direction.z = -cos(glm::radians(-pitch))*cos(glm::radians(yaw));
    return glm::normalize(direction);
}

float Camera::getPitch() {
    return pitch;
}

float Camera::getYaw() {
    return yaw;
}