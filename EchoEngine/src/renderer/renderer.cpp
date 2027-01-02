#include <renderer/renderer.h>
#include <renderer/core/window.h>
#include <renderer/scene.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Renderer::Renderer(Window& window) {
    this->window = &window;
}

void Renderer::initialize() {
    // Initialization code for the renderer

    //Rendering Commands
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //Set the color that opengl will use to clear the color buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //Clear the color buffer

    //Camera / View / Projection setup
    this->view = this->window->getCamera().GetViewMatrix();
    this->projection = glm::perspective(glm::radians(45.0f), this->window->getAspectRatio(), 0.1f, 100.0f);
}

void Renderer::render(Scene& scene) {
    
    // Rendering code for the scene

    for (unsigned int i = 0; i < scene.getGameObjects().size(); i++)
    {
        GameObject& obj = scene.getGameObjects()[i];

        //User Shader Program
        obj.getShader()->use();
        obj.getShader()->setInt("ourTexture", 0);
        obj.getShader()->setMat4("view", view);
        obj.getShader()->setMat4("projection", projection);


        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, obj.getPosition());
        if (i % 3 == 0) {
            model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(1.0f, 0.3f, 0.5f));
        }
        obj.getShader()->setMat4("model", model);

        // Bind textures for this object if needed
        obj.getTexture()->bind(0);
        obj.getMesh()->Draw();
    }
}

glm::mat4 Renderer::getViewMatrix() {
    return this->view;
}

glm::mat4 Renderer::getProjectionMatrix() {
    return this->projection;
}