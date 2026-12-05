#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>

#include "shader.h"
#include "camera.h"
#include "mesh.h"
#include "body.h"
#include "physics.h"
#include "model.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void update(float frameDt);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

Camera camera(glm::vec3(4.0f, 2.0f, 7.0f), glm::vec3(0.0f, 1.0f, 0.0f), -120.0f, -15.0f);
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;


const float PHYSICS_DT = 1.0f / 120.0f;
float accumulator = 0.0f;

int fbw = SCR_WIDTH;
int fbh = SCR_HEIGHT;

std::vector<Body> bodies;
int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Red Cube", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    Shader ourShader("shader.vs", "shader.fs");

    auto cubeMesh = createCube();

    Body ground;
    ground.mesh = cubeMesh;
    ground.scale = glm::vec3(20.0f, 0.1f, 20.0f);
    ground.position = glm::vec3(0.0f, -2.05f, 0.0f);
    ground.color = glm::vec3(0.3f, 0.6f, 0.3f);
    ground.isStatic = true;
    ground.friction = 0.2f;
    bodies.push_back(ground);

    Body cube;
    cube.mesh = cubeMesh;
    cube.position = glm::vec3(0.75f, 15.0f, 0.0f);
    cube.color = glm::vec3(1.0f, 0.2f, 0.3f);
    bodies.push_back(cube);

    Body slider;
    slider.mesh = cubeMesh;
    slider.position = glm::vec3(-3.0f, -1.5f, 3.0f);
    slider.velocity = glm::vec3(5.0f, 0.0f, 0.0f);
    slider.color = glm::vec3(0.2f, 0.8f, 0.9f);
    bodies.push_back(slider);

    auto modelMesh = loadModel("models/icosphere.obj");
    if (modelMesh) {
        Body m;
        m.mesh = modelMesh;
        m.position = glm::vec3(2.0f, 5.0f, 0.0f);
        m.scale = glm::vec3(1.0f);
        m.color = glm::vec3(0.9f, 0.7f, 0.2f);
        m.collider = ColliderType::Sphere;
        bodies.push_back(m);

        Body m1;
        m1.mesh = modelMesh;
        m1.position = glm::vec3(0.0f, 9.0f, 0.0f);
        m1.scale = glm::vec3(0.5f);
        m1.color = glm::vec3(0.2f, 0.1f, 0.7f);
        m1.collider = ColliderType::Sphere;
        bodies.push_back(m1);
    }
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);
        update(deltaTime);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ourShader.use();
        
        float aspect = fbh > 0 ? (float)fbw / fbh : 1.0f;
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom),
            aspect, 0.1f, 100.0f);
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", camera.GetViewMatrix());
        
        for (const Body& b : bodies) {
            ourShader.setMat4("model", b.modelMatrix());
            ourShader.setVec3("color", b.color);
            b.mesh->draw();
        }


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    bodies.clear();
    cubeMesh.reset();
    modelMesh.reset();
    glDeleteProgram(ourShader.ID);
    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    fbw = width;
    fbh = height;
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void update(float frameDt) {
    accumulator += std::min(frameDt, 0.25f);
    while (accumulator >= PHYSICS_DT) {
        stepWorld(bodies, PHYSICS_DT);
        accumulator -= PHYSICS_DT;
    }
}
