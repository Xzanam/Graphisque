#ifndef APPLICATION_H
#define APPLICATION_H

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <glm/gtc/matrix_transform.hpp>

#include "Globals.h"
#include "GLBuffer.h"
#include "GLVertexArray.h"
#include "Shader.h"
#include "Camera.h"

#include "Grid3D.h"
#include "Cube.h"
#include "Axes.h"
#include "Equations.h"

struct AppSpecs
{
    std::string title;
    int width;
    int height;
    
    static AppSpecs _default() { 
        return AppSpecs { 
            "Graphisque", 
            G_WinWidth, 
            G_WinHeight, 
        };
        
    }
};

class Application
{
private:
    AppSpecs _specs;
    GLFWwindow *window; // Pointer to the GLFW window
    std::string title;  // Title of the application
    int WIN_WIDTH;      // Width of the window
    int WIN_HEIGHT;     // Height of the window
    glm::mat4 projection;
    float deltaTime;
    float lastFrame;
    static Application *getApplicationPtr(GLFWwindow *window); // Static method to get the application pointer from GLFW window user pointer

    std::unique_ptr<Shader> _mainShader;
    std::unique_ptr<Camera> devCamera; //Debug  Camera
    Camera* activeCamera; // an observer only variable for the scene camera
    std::unique_ptr<OrbitalCamera> orbitCamera;

    std::unique_ptr<Grid3D> grid3D;
    bool _isCursorHidden;
    bool _isDevCamEnabled;

    bool _isDragging = false;

    std::unique_ptr<Axes> axes;
    std::unique_ptr<Equation> equation;

    Cube *cube;
    void setupCallbacks();

public:
    double _lastX, _lastY;
    bool _firstMouse = true;
    Application(const std::string &title = "Default", int width = G_WinWidth, int height = G_WinHeight);
    Application(const AppSpecs specs); 
    bool init();
    bool initGLFW();
    bool initShader();
    void initGrid3D();
    bool initImgui();
    bool isDragging();
    void processInput(float deltaTime);

    void render(float deltaTime);
    void update(float deltaTime);

    void run();

    // update projection matrix
    void updateProjectionMatrix();
    void updateViewMatrix() const;
    void processCameraMovement(float deltaTime);

    // callback functions
    static void framebuffer_size_callback(GLFWwindow *window, int width, int height);
    static void cursor_pos_callback(GLFWwindow *window, double xPosIn, double yPosIn);
    static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
    static void mouseButton_callback(GLFWwindow *window, int button, int action, int mods);

    ~Application();
};

#endif // APPLICATION_H