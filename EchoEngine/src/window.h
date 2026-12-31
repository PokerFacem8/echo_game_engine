// A2DD.h
#ifndef window_H
#define window_H

#include <glad/glad.h> // include glad to get all the required OpenGL headers
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <camera.h>


class Window
{
    public:

        bool imguiVisible = false;

        //Constructor
        Window();

        //Methods
        void processInput();
        GLFWwindow* getWindow();
        const Camera& getCamera();
        int getWindowWidth();
        int getWindowHeight();
        float getAspectRatio();

    private:
        bool f1WasPressed = false;
        GLFWwindow* generateWindow();
        
};



#endif
