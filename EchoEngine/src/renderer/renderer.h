#ifndef RENDERER_H
#define RENDERER_H

#include <renderer/scene.h>
#include <renderer/core/window.h>
    
class Renderer {
    public:

        //Constructor
        Renderer(Window& window);
        
        //Methods
        void initialize();
        void render(Scene& scene);
        glm::mat4 getViewMatrix();
        glm::mat4 getProjectionMatrix();

    private:
        unsigned int id;
        Window* window;
        glm::mat4 view;
        glm::mat4 projection;
};

#endif