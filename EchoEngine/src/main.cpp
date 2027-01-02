#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <renderer/core/window.h>
#include <renderer/core/camera.h>
#include <renderer/shaders/shader.h>
#include <renderer/texture.h>
#include <renderer/mesh.h>
#include <renderer/game_object.h>
#include <renderer/renderer.h>







int main(int argc, char** argv) {

    //Create Window 
    Window window = Window();

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------

    float vertices[] = {
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, //Pos/Text
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
    };

    std::vector<Vertex> cube;
    for (int i = 0; i < sizeof(vertices) / sizeof(float); i += 5)
    {
        Vertex v;

        // Position
        v.Position = glm::vec3(
            vertices[i + 0],
            vertices[i + 1],
            vertices[i + 2]
        );

        // Missing normals → set zero for now
        v.Normal = glm::vec3(0.0f, 0.0f, 0.0f);

        // Texture coordinates
        v.TexCoords = glm::vec2(
            vertices[i + 3],
            vertices[i + 4]
        );

        cube.push_back(v);
    }



    //TEXTURES 1
    Texture texture1 = Texture();
    texture1.setTextureOption(GL_TEXTURE_WRAP_S, GL_REPEAT);
    texture1.setTextureOption(GL_TEXTURE_WRAP_T, GL_REPEAT);
    texture1.setTextureOption(GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    texture1.setTextureOption(GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    texture1.setTextureData("assets/container.jpg", GL_RGB);

    Mesh cubeMesh = Mesh(cube, std::vector<unsigned int>());

    //Load Shaders
    Shader shaderProgram("shaders/vertexShader.txt", "shaders/fragmentShader.txt");

    
    // Initialize game objects
    std::vector<GameObject> gameObjects;
    for (unsigned int i = 0; i < 1000; i++) {
        GameObject obj = GameObject(i, "GameObject");
        obj.setMesh(&cubeMesh);
        obj.setTexture(&texture1);
        obj.setPosition(glm::vec3(rand() % 100 - 50, rand() % 100 - 50, rand() % 100 - 50));
        obj.setShader(&shaderProgram);
        gameObjects.push_back(obj);
    }

    Scene scene = Scene(0, "MainScene");
    scene.setGameObjects(gameObjects);

    //Game Loop
    while (!glfwWindowShouldClose(window.getWindow()))
    {
   
        //Input
        window.processInput();

        // ImGui frame / Load main menu
        window.beginImGuiFrame();
        window.loadMainMenu();

        // Renderer
        Renderer renderer = Renderer(window);
        renderer.initialize();

        // Render the scene
        renderer.render(scene);

        // Render ImGui (do this LAST, after your 3D rendering)
        window.endImGuiFrame();

        // glfw: swap buffers and poll IO events(keys pressed / released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window.getWindow()); //Swap the front and back buffers
        glfwPollEvents(); //Check if some event is triggered
        //Note: The glClearColor function is a state-setting function and glClear is a state-using function in that it uses the current state to retrieve the clearing color from.

    }

    // Cleanup ImGui
    window.destroyImGui();

    // Delete shader and mesh resources
    texture1.deleteTexture();
    shaderProgram.deleteShader();
    cubeMesh.deleteMesh();

    glfwTerminate(); //Clean all GLFW allocated resources
    return 0;
}


