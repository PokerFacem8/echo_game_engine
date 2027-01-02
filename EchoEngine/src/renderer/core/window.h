// A2DD.h
#ifndef window_H
#define window_H

#include <glad/glad.h> // include glad to get all the required OpenGL headers
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <renderer/core/camera.h>


class Window
{
    public:

        //Constructor
        Window();

        //Methods
        void processInput();
        GLFWwindow* generateWindow();
        GLFWwindow* getWindow();
        const Camera& getCamera();
        int getWindowWidth();
        int getWindowHeight();
        float getAspectRatio();
        void beginImGuiFrame();
        void endImGuiFrame();
        void loadMainMenu();
        void destroyImGui();

    private:

        // The main GLFW window instance
        GLFWwindow* window = nullptr;

        // Default Resolution
        static const unsigned int SCR_WIDTH = 1280;
        static const unsigned int SCR_HEIGHT = 800;

        // Default Camera
        Camera camera = Camera(glm::vec3(0.0f, 0.0f, 3.0f));
        float lastX = SCR_WIDTH / 2.0f;
        float lastY = SCR_HEIGHT / 2.0f;

        //Timing
        float deltaTime = 0.0f;	// Time between current frame and last frame
        float lastFrame = 0.0f; // Time of last frame

        // Input States
        bool firstMouse = true;   
        bool f1WasPressed = false;
        bool imguiVisible = false;

        static void win_framebuffer_size_callback(GLFWwindow* window, int width, int height);
        static void win_mouse_callback(GLFWwindow* window, double xpos, double ypos);
};



#endif
