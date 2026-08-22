#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "engine/Shader.h"
#include "engine/Mesh.h"
#include "engine/Camera.h"

#include <iostream>
#include <memory>

// Window settings
constexpr unsigned int SCR_WIDTH = 1024;
constexpr unsigned int SCR_HEIGHT = 768;

// Camera
std::unique_ptr<Camera> camera;

// Timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Function declarations
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

int main() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Configure GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create window
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL C++ Template", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Load OpenGL function pointers with GLAD
    const int gladVersion = gladLoadGL(glfwGetProcAddress);
    if (gladVersion == 0) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Print OpenGL version
    std::cout << "Loaded OpenGL " << GLAD_VERSION_MAJOR(gladVersion) << "." << GLAD_VERSION_MINOR(gladVersion) << " via GLAD" << std::endl;
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Create shader program and mesh in a scope to ensure cleanup before glfwTerminate
    {
        const Shader shader("shaders/basic.vert", "shaders/basic.frag");
        const Mesh cube = Mesh::CreateCube();

        // Create camera
        camera = std::make_unique<Camera>(45.0f, static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT), 0.1f, 100.0f);
        camera->SetPosition(glm::vec3(0.0f, 0.0f, 3.0f));

        std::cout << "\n=== Controls ===" << std::endl;
        std::cout << "CTRL+Q: Quit application" << std::endl;
        std::cout << "ESC: Also quits" << std::endl;
        std::cout << "Close window: Quit" << std::endl;
        std::cout << "\nRotating colored cube demo started!" << std::endl;

        // Game loop
        while (!glfwWindowShouldClose(window)) {
            // Calculate delta time
            const auto currentFrame = static_cast<float>(glfwGetTime());
            deltaTime = currentFrame - lastFrame;
            lastFrame = currentFrame;

            // Input
            processInput(window);

            // Render
            glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Use shader
            shader.Use();

            // Create transformations
            auto model = glm::mat4(1.0f);
            model = glm::rotate(model, currentFrame * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

            glm::mat4 view = camera->GetViewMatrix();
            glm::mat4 projection = camera->GetProjectionMatrix();

            // Set uniforms
            shader.SetMat4("model", model);
            shader.SetMat4("view", view);
            shader.SetMat4("projection", projection);

            // Draw cube
            cube.Draw();

            // Swap buffers and poll events
            glfwSwapBuffers(window);
            glfwPollEvents();
        }

        // Cleanup OpenGL objects before terminating GLFW
        camera.reset();
        // shader and cube destructors will be called here when scope ends
    }

    // Now safe to terminate GLFW - all OpenGL objects are destroyed
    glfwTerminate();
    std::cout << "\nApplication closed cleanly. RAII cleanup complete!" << std::endl;
    return 0;
}

void framebuffer_size_callback(GLFWwindow* /*window*/, const int width, const int height) {
    glViewport(0, 0, width, height);
    if (camera) {
        camera->UpdateAspectRatio(static_cast<float>(width) / static_cast<float>(height));
    }
}

void processInput(GLFWwindow* window) {
    // CTRL+Q to quit
    if ((glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || 
         glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS) &&
        glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    // ESC to quit
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}
